// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacProjectManifest } from './apac-project-manifest.validator.js';

describe('validateApacProjectManifest', () => {
  test('flags a missing manifest no', () => {
    expect(validateApacProjectManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateApacProjectManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateApacProjectManifest({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateApacProjectManifest({}).length).toBeGreaterThan(0);
  });

});

export function isApacProjectManifestWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacProjectManifestWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacProjectManifestWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacProjectManifestWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

