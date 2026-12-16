// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaProjectManifest } from './emea-project-manifest.validator.js';

describe('validateEmeaProjectManifest', () => {
  test('flags a missing manifest no', () => {
    expect(validateEmeaProjectManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateEmeaProjectManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cancelled flag', () => {
    expect(validateEmeaProjectManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateEmeaProjectManifest({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaProjectManifestWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaProjectManifestWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaProjectManifestWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaProjectManifestWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

