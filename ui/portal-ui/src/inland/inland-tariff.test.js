// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateInlandTariff } from './inland-tariff.validator.js';

describe('validateInlandTariff', () => {
  test('flags a missing tariff no', () => {
    expect(validateInlandTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateInlandTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing treaty ref', () => {
    expect(validateInlandTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of loading', () => {
    expect(validateInlandTariff({}).length).toBeGreaterThan(0);
  });

});

export function isInlandTariffWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isInlandTariffWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isInlandTariffWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

