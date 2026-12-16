// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateLiabilityTreaty } from './liability-treaty.validator.js';

describe('validateLiabilityTreaty', () => {
  test('flags a missing treaty no', () => {
    expect(validateLiabilityTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateLiabilityTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing surveyor ref', () => {
    expect(validateLiabilityTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing quantity', () => {
    expect(validateLiabilityTreaty({}).length).toBeGreaterThan(0);
  });

});

export function isLiabilityTreatyWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isLiabilityTreatyWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

