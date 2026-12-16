// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacOffshoreSettlement } from './apac-offshore-settlement.validator.js';

describe('validateApacOffshoreSettlement', () => {
  test('flags a missing settlement no', () => {
    expect(validateApacOffshoreSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateApacOffshoreSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing surveyor ref', () => {
    expect(validateApacOffshoreSettlement({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateApacOffshoreSettlement({}).length).toBeGreaterThan(0);
  });

});

export function isApacOffshoreSettlementWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacOffshoreSettlementWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacOffshoreSettlementWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacOffshoreSettlementWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacOffshoreSettlementWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacOffshoreSettlementWithinAppetite3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacOffshoreSettlementWithinAppetite4(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

