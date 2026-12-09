# -*- coding: utf-8 -*-

import datetime as dt
import pandas as pd

import logging
logger = logging.getLogger(__name__)

import OIVariant
import OISpecification
from lib import OREPython as orep


#####################################################################################
#####
def advanceDate(date, period):
    qy = OI_Variant(0)
    qv = OI_Variant(
            list([
                     ["HANDLE",       "TARGET"],
                     ["DATE",         date.isoformat()],
                     ["PERIOD",       period],
                     ["ROLL_MODE",    "UNADJUSTED"],
                ]))
    spec = orep.Specification(qv.v)
    qy.v = orep.OI_Query_PY("CALENDAR","ADVANCE", spec)
    return qy.get()
