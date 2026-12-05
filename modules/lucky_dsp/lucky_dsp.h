/*******************************************************************************
 BEGIN_JUCE_MODULE_DECLARATION

  ID:                 lucky_dsp
  vendor:             Lucky Labs
  version:            0.1.0
  name:               Lucky Labs DSP
  description:        DSP shared by the Lucky plugins.
  license:            AGPLv3
  minimumCppStandard: 20

  dependencies:       juce_core, juce_audio_basics
  OSXFrameworks:      AudioToolbox

 END_JUCE_MODULE_DECLARATION
*******************************************************************************/

#pragma once
#define LUCKY_DSP_H_INCLUDED

#include <juce_core/juce_core.h>
#include <juce_audio_basics/juce_audio_basics.h>

#include "dsp/KWeighting.h"
#include "dsp/Resampler.h"
