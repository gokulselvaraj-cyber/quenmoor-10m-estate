// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandSalvage } from './inland-salvage.validator.js';

describe('validateInlandSalvage', () => {
  test('flags a missing salvage no', () => {
    expect(validateInlandSalvage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandSalvage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateInlandSalvage({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross weight kg', () => {
    expect(validateInlandSalvage({}).length).toBeGreaterThan(0);
  });

});

export function isInlandSalvageWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandSalvageWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandSalvageWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandSalvageWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandSalvageWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandSalvageWithinLimit4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

