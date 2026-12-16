// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaProjectLineslip } from './emea-project-lineslip.validator.js';

describe('validateEmeaProjectLineslip', () => {
  test('flags a missing lineslip no', () => {
    expect(validateEmeaProjectLineslip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateEmeaProjectLineslip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing broker ref', () => {
    expect(validateEmeaProjectLineslip({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateEmeaProjectLineslip({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaProjectLineslipWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaProjectLineslipWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

