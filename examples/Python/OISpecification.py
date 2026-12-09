# -*- coding: utf-8 -*-

import json
import re
import xml.etree.ElementTree as ET
import numpy as np

import OIVariant
from lib import OREPython as orep


#####################################################################################
#####
class OI_Specification:

    def __init__(self, specList=list()):
        self.specList = specList


    def readXMLVariant(self, treeVar):
        vt = treeVar.find('VType').text
        if (vt!='VARIANT'):
            if (vt=='EMPTY'):
                return None
            elif (vt=='BOOL'):
                return (treeVar.find('VValue').text == 'TRUE')
            elif (vt=='STRING'):
                return (treeVar.find('VValue').text).replace('"', '')
            elif (vt=='INTEGER'):
                return int(treeVar.find('VValue').text)
            elif (vt=='LONG'):
                return int(treeVar.find('VValue').text)
            elif (vt=='DOUBLE'):
                return float(treeVar.find('VValue').text)
            else:
                raise TypeError('Error with variant type %s!\n' %vt)
        else:
            vv = None
            i = -1
            for vt_ in treeVar.iter('VType'):
                i = i+1
                if (i>0): ## first VARIANT is for treeVar, second for content
                    vd = re.findall(r'Rows=([0-9]+) Cols=([0-9]+)', treeVar.find('VDim').text)
                    rows = int(vd[0][0])
                    cols = int(vd[0][1])
                    t = treeVar.find('VValue').text
                    t = t.replace('"', '').split('\n')
                    t = [s if (s[-1]==']') else s[0:-1] for s in t ]
                    vv = [(s.strip())[1:-1].split(',') for s in t if len(s)>0]
                    vv = [[ll for ll in l if len(ll)>0] for l in vv]
                    vv = [l for l in vv if len(l)>0]

                    if (vt_.text=='EMPTY'):
                        return None
                    elif (vt_.text=='BOOL'):
                        return [[ll=='TRUE' for ll in l] for l in vv]
                    elif ((vt_.text=='INTEGER') or (vt_.text=='LONG')):
                        return np.array(vv, dtype=np.int16).tolist()
                    elif (vt_.text=='DOUBLE'):
                        return np.array(vv, dtype=np.float64).tolist()
                    else:
                        return vv


    def readXML(self, fileDir, filename=None):

       ##### delete current list
       self.specList.clear()

       ##### read json specifications
       xml = ET.parse(fileDir + (('/' + filename) if filename is not(None) else ''))

       ##### put into manipulatable list
       root = xml.getroot()
       for child in root:
           for hndl in child.findall('Handle'):
               spec = {}
               for spec__ in child.findall('Specification'):
                   for item in spec__.findall('SItem'):
                         shndl = item.find('SHandle').text
                         sgrup = item.find('SGroup').text
                         svari = item.find('Variant')
                         svval = self.readXMLVariant(svari)
                         if (shndl!=None):
                             spec[shndl] = (svval, sgrup)
               h = hndl.text
               if (h is None):
                   h = 'NONE'
               self.specList.append((child.text.replace('\n', '').replace(' ', ''), h.replace('\n', '').replace(' ', ''), spec))


    def readJSON(self, fileDir, filename):

       ##### delete current list
       self.specList.clear()

       ##### read json specifications
       with open(fileDir + '/' + filename) as f_in:
           jd = json.load(f_in)

       ##### put into manipulatable list
       for f in jd['Functions']:
           f_ = f['Function']
           h_ = f['Handle']
           s_ = f['Specification']
           spec = {}
           for sitem in s_:
               sh = sitem['SHandle']
               sg = sitem['SGroup']
               sv = sitem['Variant']['VValue']
               if (sh!=None):
                   spec[sh] = (sv, sg)

           self.specList.append((f_, h_, spec))


    def runSpecs(self, specList_=None):

       fmslibReturnValues = []
       if not(specList_):
           tSpecs = self.specList.copy()
       else:
           tSpecs = specList_.copy()

       s = 0
       while (s < len(tSpecs)):
           try:
                s_ = tSpecs[s]
                flSpec = orep.Specification()
                for skey, svalue in s_[2].items():
                    sv = SB_Variant(svalue[0])
                    if (svalue[1]!=None):
                        orep.specPutGroup(flSpec, sv.v, skey, svalue[1])
                    else:
                        orep.specPut(flSpec, sv.v, skey)

                func = orep.FL_Function(s_[0], s_[1], flSpec)
                ## print(func)
                fmslibReturnValues.append((s_[0], s_[1], func))
                del tSpecs[s]
                s = 0
           except Exception as err:
               ## except (OSError, RuntimeError, TypeError, NameError) as err:
               ## print('Error: ' + str(err))
               fmslibReturnValues.append((s_[0], s_[1], 'Error: ' + str(err)))
               s = s+1

       return fmslibReturnValues


    def runSpec(self, func, handle):

        for s_ in self.specList:
            if ((s_[0] == func) and (s_[1] == handle)):
                return self.runSpecs([s_])

        return print(func + ' - ' + handle + ' : can\'t find specification.')


    def getItem(self, func, handle, item):
        for s_ in self.specList:
            if ((s_[0] == func) and (s_[1] == handle)):
                try:
                     # print(func + ' - ' + handle + ' : setting item \'' + item + '\' from ' +    str(s_[2][item][0]) + ' to ' + str(value))
                     return s_[2][item]
                except:
                     print(func + ' - ' + handle + ' : can\'t find \'' + item + '\'')
                break
    
    
    def setItem(self, func, handle, item, value):
        for s_ in self.specList:
            if ((s_[0] == func) and (s_[1] == handle)):
                try:
                     # print(func + ' - ' + handle + ' : setting item \'' + item + '\' from ' +    str(s_[2][item][0]) + ' to ' + str(value))
                     s_[2][item] = (value, s_[2][item][1])
                except:
                     print(func + ' - ' + handle + ' : can\'t find \'' + item + '\'')
                break
    
    
    def addItem(self, func, handle, item, value):
        for s_ in self.specList:
            if ((s_[0] == func) and (s_[1] == handle)):
                try:
                     s_[2][item] = (value, None)
                     # print(func + ' - ' + handle + ' : set item \'' + item + '\' to ' + str(value))
                except:
                     print(func + ' - ' + handle + ' : can\'t add \'' + item + '\'')
                break
    
    
    def getSpec(self, func, handle):
        for s_ in self.specList:
            if ((s_[0] == func) and (s_[1] == handle)):
                return s_[2].copy()
        return None
    
    
    def putSpec(self, func, handle, spec):
        for s_ in self.specList:
            if ((s_[0] == func) and (s_[1] == handle)):
                s_ = (s_[0], s_[1], spec.copy())
                return
        self.specList.append((func, handle, spec))
    
    
    
    


