// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaInlandIncident } from './emea-inland-incident.validator.js';

describe('validateEmeaInlandIncident', () => {
  test('flags a missing incident no', () => {
    expect(validateEmeaInlandIncident({}).length).toBeGreaterThan(0);
  });

  test('flags a missing inland ref', () => {
    expect(validateEmeaInlandIncident({}).length).toBeGreaterThan(0);
  });

  test('flags a missing rate pct', () => {
    expect(validateEmeaInlandIncident({}).length).toBeGreaterThan(0);
  });

  test('flags a missing container count', () => {
    expect(validateEmeaInlandIncident({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaInlandIncidentWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaInlandIncidentWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaInlandIncidentWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaInlandIncidentWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaInlandIncidentWithinLimit3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaInlandIncidentWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

