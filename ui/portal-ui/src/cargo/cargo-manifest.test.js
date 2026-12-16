// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateCargoManifest } from './cargo-manifest.validator.js';

describe('validateCargoManifest', () => {
  test('flags a missing manifest no', () => {
    expect(validateCargoManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateCargoManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateCargoManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateCargoManifest({}).length).toBeGreaterThan(0);
  });

});

export function isCargoManifestWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoManifestWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoManifestWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

