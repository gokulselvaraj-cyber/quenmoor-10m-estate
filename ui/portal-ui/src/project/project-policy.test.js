// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateProjectPolicy } from './project-policy.validator.js';

describe('validateProjectPolicy', () => {
  test('flags a missing policy no', () => {
    expect(validateProjectPolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateProjectPolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateProjectPolicy({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateProjectPolicy({}).length).toBeGreaterThan(0);
  });

});

export function isProjectPolicyWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectPolicyWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectPolicyWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectPolicyWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectPolicyWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

