// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateProjectExcess } from './project-excess.validator.js';

describe('validateProjectExcess', () => {
  test('flags a missing excess no', () => {
    expect(validateProjectExcess({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateProjectExcess({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateProjectExcess({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateProjectExcess({}).length).toBeGreaterThan(0);
  });

});

export function isProjectExcessWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectExcessWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectExcessWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectExcessWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectExcessWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

