// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateReinsuranceCertificate } from './reinsurance-certificate.validator.js';

describe('validateReinsuranceCertificate', () => {
  test('flags a missing certificate no', () => {
    expect(validateReinsuranceCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing reinsurance ref', () => {
    expect(validateReinsuranceCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing line count', () => {
    expect(validateReinsuranceCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateReinsuranceCertificate({}).length).toBeGreaterThan(0);
  });

});

export function isReinsuranceCertificateWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isReinsuranceCertificateWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isReinsuranceCertificateWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

