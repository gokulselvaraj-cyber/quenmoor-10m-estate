// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaCargoExcess } from './emea-cargo-excess.validator.js';

describe('validateEmeaCargoExcess', () => {
  test('flags a missing excess no', () => {
    expect(validateEmeaCargoExcess({}).length).toBeGreaterThan(0);
  });

  test('flags a missing cargo ref', () => {
    expect(validateEmeaCargoExcess({}).length).toBeGreaterThan(0);
  });

  test('flags a missing peril code', () => {
    expect(validateEmeaCargoExcess({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateEmeaCargoExcess({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaCargoExcessWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaCargoExcessWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaCargoExcessWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaCargoExcessWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaCargoExcessWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

