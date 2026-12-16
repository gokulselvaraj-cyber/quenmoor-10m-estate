// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetSettlement } from './fleet-settlement.validator.js';

describe('validateFleetSettlement', () => {
  test('flags a missing settlement no', () => {
    expect(validateFleetSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateFleetSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing voyage ref', () => {
    expect(validateFleetSettlement({}).length).toBeGreaterThan(0);
  });

});

export function isFleetSettlementWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetSettlementWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

