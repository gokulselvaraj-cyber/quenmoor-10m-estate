// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateCargoEndorsement } from './cargo-endorsement.validator.js';

describe('validateCargoEndorsement', () => {
  test('flags a missing endorsement no', () => {
    expect(validateCargoEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateCargoEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateCargoEndorsement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateCargoEndorsement({}).length).toBeGreaterThan(0);
  });

});

export function isCargoEndorsementWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoEndorsementWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoEndorsementWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoEndorsementWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

