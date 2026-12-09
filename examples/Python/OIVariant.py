
from lib import OREPython as orep

class OI_Variant:

    def __init__(self, value=None):
        if isinstance(value, list):
            self.v = orep.newVariant(value)
        else:
            self.v = orep.Variant(value)

    def get(self):
        # DTA::Variant wraps a std::variant; its alternatives are not exposed as
        # attributes, so values are read through the typed accessors.
        t = orep.vtype(self.v)
        if t == 0:
            return "Empty"
        elif t == 2:
            return orep.getInt(self.v)
        elif t == 4:
            return orep.getLong(self.v)
        elif t == 8:
            return orep.getDouble(self.v)
        elif t == 16:
            return orep.getString(self.v)
        elif t == 32:
            return orep.getBool(self.v)
        elif t == 64:
            return self.getv()
        elif t == 128:
            return "Error"
        return "Unknown"

    def getv(self):
        if orep.vtype(self.v) == 64 :
            lin = orep.newPy(self.v)
            v = OI_Variant(0)
            lout = list()
            for l in lin:
                lout_ = list()
                for l_ in l:
                    v.v = l_
                    lout_.append(v.get())
                lout.append(lout_)
            return lout

    def type(self):
        return orep.vtype(self.v)

