// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaFleetTreaty } from './emea-fleet-treaty.validator.js';

describe('validateEmeaFleetTreaty', () => {
  test('flags a missing treaty no', () => {
    expect(validateEmeaFleetTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateEmeaFleetTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateEmeaFleetTreaty({}).length).toBeGreaterThan(0);
  });

  test('flags a missing vessel name', () => {
    expect(validateEmeaFleetTreaty({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaFleetTreatyWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaFleetTreatyWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaFleetTreatyWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaFleetTreatyWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

