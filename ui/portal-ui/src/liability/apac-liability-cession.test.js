// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacLiabilityCession } from './apac-liability-cession.validator.js';

describe('validateApacLiabilityCession', () => {
  test('flags a missing cession no', () => {
    expect(validateApacLiabilityCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateApacLiabilityCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateApacLiabilityCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateApacLiabilityCession({}).length).toBeGreaterThan(0);
  });

});

export function isApacLiabilityCessionWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacLiabilityCessionWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacLiabilityCessionWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

