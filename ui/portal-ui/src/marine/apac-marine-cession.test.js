// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacMarineCession } from './apac-marine-cession.validator.js';

describe('validateApacMarineCession', () => {
  test('flags a missing cession no', () => {
    expect(validateApacMarineCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateApacMarineCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateApacMarineCession({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created by', () => {
    expect(validateApacMarineCession({}).length).toBeGreaterThan(0);
  });

});

export function isApacMarineCessionWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacMarineCessionWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacMarineCessionWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacMarineCessionWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacMarineCessionWithinTolerance3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacMarineCessionWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacMarineCessionWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

