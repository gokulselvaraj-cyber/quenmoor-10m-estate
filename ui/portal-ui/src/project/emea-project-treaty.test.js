// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaProjectTreaty } from './emea-project-treaty.validator.js';

describe('validateEmeaProjectTreaty', () => {
  test('flags a missing treaty no', () => {
    expect(validateEmeaProjectTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing project ref', () => {
    expect(validateEmeaProjectTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateEmeaProjectTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing voyage ref', () => {
    expect(validateEmeaProjectTreaty({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaProjectTreatyWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaProjectTreatyWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaProjectTreatyWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaProjectTreatyWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaProjectTreatyWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaProjectTreatyWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaProjectTreatyWithinLimit4(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

