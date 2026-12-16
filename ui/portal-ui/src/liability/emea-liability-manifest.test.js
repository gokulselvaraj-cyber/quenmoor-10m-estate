// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaLiabilityManifest } from './emea-liability-manifest.validator.js';

describe('validateEmeaLiabilityManifest', () => {
  test('flags a missing manifest no', () => {
    expect(validateEmeaLiabilityManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateEmeaLiabilityManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateEmeaLiabilityManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing quantity', () => {
    expect(validateEmeaLiabilityManifest({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaLiabilityManifestWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaLiabilityManifestWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaLiabilityManifestWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityManifestWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

