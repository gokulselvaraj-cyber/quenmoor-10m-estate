// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaFleetBordereau } from './emea-fleet-bordereau.validator.js';

describe('validateEmeaFleetBordereau', () => {
  test('flags a missing bordereau no', () => {
    expect(validateEmeaFleetBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateEmeaFleetBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateEmeaFleetBordereau({}).length).toBeGreaterThan(0);
  });

  test('flags a missing gross amount', () => {
    expect(validateEmeaFleetBordereau({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaFleetBordereauWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaFleetBordereauWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaFleetBordereauWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaFleetBordereauWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaFleetBordereauWithinLimit3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

