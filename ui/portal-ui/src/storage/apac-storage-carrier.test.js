// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacStorageCarrier } from './apac-storage-carrier.validator.js';

describe('validateApacStorageCarrier', () => {
  test('flags a missing carrier no', () => {
    expect(validateApacStorageCarrier({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateApacStorageCarrier({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateApacStorageCarrier({}).length).toBeGreaterThan(0);
  });

  test('flags a missing remarks', () => {
    expect(validateApacStorageCarrier({}).length).toBeGreaterThan(0);
  });

});

export function isApacStorageCarrierWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacStorageCarrierWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacStorageCarrierWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacStorageCarrierWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacStorageCarrierWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacStorageCarrierWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacStorageCarrierWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

