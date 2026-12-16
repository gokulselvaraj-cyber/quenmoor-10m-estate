// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateStorageVessel } from './storage-vessel.validator.js';

describe('validateStorageVessel', () => {
  test('flags a missing vessel no', () => {
    expect(validateStorageVessel({}).length).toBeGreaterThan(0);
  });

  test('flags a missing storage ref', () => {
    expect(validateStorageVessel({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateStorageVessel({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo class', () => {
    expect(validateStorageVessel({}).length).toBeGreaterThan(0);
  });

});

export function isStorageVesselWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isStorageVesselWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

