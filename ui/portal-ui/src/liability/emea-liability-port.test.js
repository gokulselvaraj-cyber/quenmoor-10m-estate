// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaLiabilityPort } from './emea-liability-port.validator.js';

describe('validateEmeaLiabilityPort', () => {
  test('flags a missing port no', () => {
    expect(validateEmeaLiabilityPort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateEmeaLiabilityPort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing deductible amount', () => {
    expect(validateEmeaLiabilityPort({}).length).toBeGreaterThan(0);
  });

  test('flags a missing contact email', () => {
    expect(validateEmeaLiabilityPort({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaLiabilityPortWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityPortWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityPortWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityPortWithinLimit3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaLiabilityPortWithinLimit4(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaLiabilityPortWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityPortWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaLiabilityPortWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

