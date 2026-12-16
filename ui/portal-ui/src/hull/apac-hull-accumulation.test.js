// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacHullAccumulation } from './apac-hull-accumulation.validator.js';

describe('validateApacHullAccumulation', () => {
  test('flags a missing accumulation no', () => {
    expect(validateApacHullAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateApacHullAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing treaty ref', () => {
    expect(validateApacHullAccumulation({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateApacHullAccumulation({}).length).toBeGreaterThan(0);
  });

});

export function isApacHullAccumulationWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacHullAccumulationWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacHullAccumulationWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacHullAccumulationWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacHullAccumulationWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacHullAccumulationWithinTolerance3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacHullAccumulationWithinTolerance4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

