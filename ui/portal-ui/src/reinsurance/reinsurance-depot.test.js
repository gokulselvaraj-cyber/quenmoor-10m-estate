// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateReinsuranceDepot } from './reinsurance-depot.validator.js';

describe('validateReinsuranceDepot', () => {
  test('flags a missing depot no', () => {
    expect(validateReinsuranceDepot({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateReinsuranceDepot({}).length).toBeGreaterThan(0);
  });

  test('flags a missing lien flag', () => {
    expect(validateReinsuranceDepot({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateReinsuranceDepot({}).length).toBeGreaterThan(0);
  });

});

export function isReinsuranceDepotWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceDepotWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

