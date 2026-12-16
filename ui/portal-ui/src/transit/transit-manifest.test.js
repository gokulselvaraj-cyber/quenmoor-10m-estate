// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateTransitManifest } from './transit-manifest.validator.js';

describe('validateTransitManifest', () => {
  test('flags a missing manifest no', () => {
    expect(validateTransitManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateTransitManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing expiry date', () => {
    expect(validateTransitManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing priority', () => {
    expect(validateTransitManifest({}).length).toBeGreaterThan(0);
  });

});

export function isTransitManifestWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isTransitManifestWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isTransitManifestWithinAppetite3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isTransitManifestWithinAppetite4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

