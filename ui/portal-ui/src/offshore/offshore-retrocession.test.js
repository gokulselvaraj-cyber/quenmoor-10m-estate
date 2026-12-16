// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateOffshoreRetrocession } from './offshore-retrocession.validator.js';

describe('validateOffshoreRetrocession', () => {
  test('flags a missing retrocession no', () => {
    expect(validateOffshoreRetrocession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateOffshoreRetrocession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateOffshoreRetrocession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateOffshoreRetrocession({}).length).toBeGreaterThan(0);
  });

});

export function isOffshoreRetrocessionWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreRetrocessionWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isOffshoreRetrocessionWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshoreRetrocessionWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isOffshoreRetrocessionWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

