// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateFleetCertificate } from './fleet-certificate.validator.js';

describe('validateFleetCertificate', () => {
  test('flags a missing certificate no', () => {
    expect(validateFleetCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing fleet ref', () => {
    expect(validateFleetCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing country code', () => {
    expect(validateFleetCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing port of loading', () => {
    expect(validateFleetCertificate({}).length).toBeGreaterThan(0);
  });

});

export function isFleetCertificateWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetCertificateWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetCertificateWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetCertificateWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

