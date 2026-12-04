#pragma once
#include "interfaces.h"

class RecordSwitch : public IRecordSwitch {
public:
  void begin() override;
  bool present() const override;
};
