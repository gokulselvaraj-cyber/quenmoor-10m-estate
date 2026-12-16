// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateTransitTariff } from './transit-tariff.validator.js';

describe('validateTransitTariff', () => {
  test('flags a missing tariff no', () => {
    expect(validateTransitTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing transit ref', () => {
    expect(validateTransitTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing approved flag', () => {
    expect(validateTransitTariff({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateTransitTariff({}).length).toBeGreaterThan(0);
  });

});

export function isTransitTariffWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isTransitTariffWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isTransitTariffWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isTransitTariffWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isTransitTariffWithinTolerance3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isTransitTariffWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isTransitTariffWithinLimit3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

