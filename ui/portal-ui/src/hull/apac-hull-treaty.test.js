// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacHullTreaty } from './apac-hull-treaty.validator.js';

describe('validateApacHullTreaty', () => {
  test('flags a missing treaty no', () => {
    expect(validateApacHullTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateApacHullTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing tax amount', () => {
    expect(validateApacHullTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateApacHullTreaty({}).length).toBeGreaterThan(0);
  });

});

export function isApacHullTreatyWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacHullTreatyWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacHullTreatyWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacHullTreatyWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacHullTreatyWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacHullTreatyWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacHullTreatyWithinAppetite3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

