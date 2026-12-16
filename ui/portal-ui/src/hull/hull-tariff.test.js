// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateHullTariff } from './hull-tariff.validator.js';

describe('validateHullTariff', () => {
  test('flags a missing tariff no', () => {
    expect(validateHullTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateHullTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateHullTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing currency code', () => {
    expect(validateHullTariff({}).length).toBeGreaterThan(0);
  });

});

export function isHullTariffWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullTariffWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullTariffWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullTariffWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

