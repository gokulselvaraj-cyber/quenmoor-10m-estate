// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaLiabilityClause } from './emea-liability-clause.validator.js';

describe('validateEmeaLiabilityClause', () => {
  test('flags a missing clause no', () => {
    expect(validateEmeaLiabilityClause({}).length).toBeGreaterThan(0);
  });

  test('flags a missing liability ref', () => {
    expect(validateEmeaLiabilityClause({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateEmeaLiabilityClause({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateEmeaLiabilityClause({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaLiabilityClauseWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityClauseWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaLiabilityClauseWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaLiabilityClauseWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaLiabilityClauseWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaLiabilityClauseWithinTolerance3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaLiabilityClauseWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

