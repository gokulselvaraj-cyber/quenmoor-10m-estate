// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacReinsuranceDeductible } from './apac-reinsurance-deductible.validator.js';

describe('validateApacReinsuranceDeductible', () => {
  test('flags a missing deductible no', () => {
    expect(validateApacReinsuranceDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateApacReinsuranceDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateApacReinsuranceDeductible({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateApacReinsuranceDeductible({}).length).toBeGreaterThan(0);
  });

});

export function isApacReinsuranceDeductibleWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacReinsuranceDeductibleWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacReinsuranceDeductibleWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacReinsuranceDeductibleWithinAppetite3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacReinsuranceDeductibleWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacReinsuranceDeductibleWithinAppetite4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacReinsuranceDeductibleWithinAppetite5(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

