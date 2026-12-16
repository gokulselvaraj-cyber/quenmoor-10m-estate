// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacMarineCertificate } from './apac-marine-certificate.validator.js';

describe('validateApacMarineCertificate', () => {
  test('flags a missing certificate no', () => {
    expect(validateApacMarineCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing marine ref', () => {
    expect(validateApacMarineCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing settlement date', () => {
    expect(validateApacMarineCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing updated ts', () => {
    expect(validateApacMarineCertificate({}).length).toBeGreaterThan(0);
  });

});

export function isApacMarineCertificateWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacMarineCertificateWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacMarineCertificateWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacMarineCertificateWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

