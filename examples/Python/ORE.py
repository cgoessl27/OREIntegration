# -*- coding: utf-8 -*-

import os, sys, re, shutil
import datetime as dt
import pandas as pd
import xml.etree.ElementTree as et
import xml.dom.minidom as xd

import logging
logger = logging.getLogger('ORE')

import OIUtilities as oiu
import OISpecification as ois
import OIVariant as oiv
from lib import OREPython as orep


####################################################################################
def runORE(handle, path, filename='ore.xml'):

    if path is not(None):
          opath = path + '/Input/' + filename
    else:
          print('Empty path.')
          return None, None, None, None

    try:
          ##### Initialize
          spec = orep.Specification()
          func = orep.OI_Function_PY("INIT_ORE", spec)
          logger.info(func)

          ##### Run ORE
          sl = oiv.OI_Variant(
                   list([
                           ["HANDLE",     handle],
                           ["ORE_XML",    opath]
                       ]))
          spec = orep.Specification(sl.v)
          res = oiv.OI_Variant()
          func = orep.OI_Function_PY("RUN_ORE", spec)
          logger.info(func)


          ##### Query results
          print('Discount factor query results:')
          for d in range(10):
               qv = oiv.OI_Variant(
                           list([
                                   ["HANDLE",       handle],
                                   ["CCY",          "EUR"],
                                   ["SCENARIO",     "default"],
                                   ["DATE",         dt.date(2026+d,12,24).toordinal() - dt.date(1900, 1, 1).toordinal() + 2]
                               ]))
               spec = orep.Specification(qv.v)
               res.v = orep.OI_Query_PY('YIELD_CURVE', 'DISCOUNT_FACTOR', spec)
               print(dt.date(2026+d,12,24).isoformat(), res.get())

          qv = oiv.OI_Variant(list([["HANDLE",        handle]]))
          spec = orep.Specification(qv.v)
          res.v = orep.OI_Query_PY('ORE', 'CASHFLOW', spec)
          cft = pd.DataFrame(res.get()[1:], columns=res.get()[0])

          res.v = orep.OI_Query_PY('ORE', 'NPV', spec)
          npv = pd.DataFrame(res.get()[1:], columns=res.get()[0])

          res.v = orep.OI_Query_PY('ORE', 'CURVES', spec)
          crv = pd.DataFrame(res.get()[1:], columns=res.get()[0])

          return npv, cft, crv, func

    except Exception as err:
          print('Unable to run ORE.', str(err))
          return None, None, None, None




####################################################################################

def main():

    ## Start logging
    logging.basicConfig(level=logging.DEBUG, ## DEBUG, INFO, WARNING, ERROR
                          format='%(asctime)s %(name)-12s %(levelname)-8s %(message)s',
                          filename=r'ORE.log',
                          filemode='a')


    path = os.getcwd() + '/../../../Examples/20260106/'
    npv, cft, crv, func = runORE("TEST", path)


if __name__=="__main__":
    main()



