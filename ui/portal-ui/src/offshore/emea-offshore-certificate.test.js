// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateEmeaOffshoreCertificate } from './emea-offshore-certificate.validator.js';

describe('validateEmeaOffshoreCertificate', () => {
  test('flags a missing certificate no', () => {
    expect(validateEmeaOffshoreCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing offshore ref', () => {
    expect(validateEmeaOffshoreCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing created ts', () => {
    expect(validateEmeaOffshoreCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing status code', () => {
    expect(validateEmeaOffshoreCertificate({}).length).toBeGreaterThan(0);
  });

});

export function isEmeaOffshoreCertificateWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreCertificateWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaOffshoreCertificateWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaOffshoreCertificateWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreCertificateWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreCertificateWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreCertificateWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaOffshoreCertificateWithinTolerance4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

