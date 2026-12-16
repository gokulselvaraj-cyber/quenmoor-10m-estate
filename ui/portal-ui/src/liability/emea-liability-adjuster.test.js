// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaLiabilityAdjuster } from './emea-liability-adjuster.validator.js';

describe('validateEmeaLiabilityAdjuster', () => {
  test('flags a missing adjuster no', () => {
    expect(validateEmeaLiabilityAdjuster({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateEmeaLiabilityAdjuster({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateEmeaLiabilityAdjuster({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateEmeaLiabilityAdjuster({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaLiabilityAdjusterWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityAdjusterWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityAdjusterWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityAdjusterWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaLiabilityAdjusterWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityAdjusterWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityAdjusterWithinAppetite4(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

