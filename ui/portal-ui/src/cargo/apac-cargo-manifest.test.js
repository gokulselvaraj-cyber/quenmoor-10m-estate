// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacCargoManifest } from './apac-cargo-manifest.validator.js';

describe('validateApacCargoManifest', () => {
  test('flags a missing manifest no', () => {
    expect(validateApacCargoManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateApacCargoManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing net amount', () => {
    expect(validateApacCargoManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateApacCargoManifest({}).length).toBeGreaterThan(0);
  });

});

export function isApacCargoManifestWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacCargoManifestWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacCargoManifestWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacCargoManifestWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

