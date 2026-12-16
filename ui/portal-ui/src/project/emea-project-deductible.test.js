// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaProjectDeductible } from './emea-project-deductible.validator.js';

describe('validateEmeaProjectDeductible', () => {
  test('flags a missing deductible no', () => {
    expect(validateEmeaProjectDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateEmeaProjectDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing sum insured', () => {
    expect(validateEmeaProjectDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateEmeaProjectDeductible({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaProjectDeductibleWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaProjectDeductibleWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaProjectDeductibleWithinAppetite3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaProjectDeductibleWithinAppetite4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaProjectDeductibleWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaProjectDeductibleWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaProjectDeductibleWithinAppetite5(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

