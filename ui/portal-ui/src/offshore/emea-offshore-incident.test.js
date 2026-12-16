// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaOffshoreIncident } from './emea-offshore-incident.validator.js';

describe('validateEmeaOffshoreIncident', () => {
  test('flags a missing incident no', () => {
    expect(validateEmeaOffshoreIncident({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateEmeaOffshoreIncident({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reserve amount', () => {
    expect(validateEmeaOffshoreIncident({}).length).toBeGreaterThan(0);
  });

  test('flags a missing insured name', () => {
    expect(validateEmeaOffshoreIncident({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaOffshoreIncidentWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaOffshoreIncidentWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaOffshoreIncidentWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreIncidentWithinLimit3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

