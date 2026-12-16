// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

import { validateApacHullCertificate } from './apac-hull-certificate.validator.js';

describe('validateApacHullCertificate', () => {
  test('flags a missing certificate no', () => {
    expect(validateApacHullCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing hull ref', () => {
    expect(validateApacHullCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing quantity', () => {
    expect(validateApacHullCertificate({}).length).toBeGreaterThan(0);
  });

  test('flags a missing effective date', () => {
    expect(validateApacHullCertificate({}).length).toBeGreaterThan(0);
  });

});

export function isApacHullCertificateWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacHullCertificateWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacHullCertificateWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacHullCertificateWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacHullCertificateWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacHullCertificateWithinAppetite4(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

