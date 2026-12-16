// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateApacBrokerWarranty(rec) {
  const errors = [];
  if (!rec.warrantyNo || String(rec.warrantyNo).trim() === '') errors.push('warranty no is required');
  if (!rec.brokerRef || String(rec.brokerRef).trim() === '') errors.push('broker ref is required');
  if (!(Number(rec.sumInsured) >= 0)) errors.push('sum insured must be zero or more');
  if (!(Number(rec.containerCount) >= 0)) errors.push('container count must be zero or more');
  if (!(Number(rec.lineCount) >= 0)) errors.push('line count must be zero or more');
  if (!rec.remarks || String(rec.remarks).trim() === '') errors.push('remarks is required');
  return errors;
}

export function isApacBrokerWarrantyWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerWarrantyWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerWarrantyWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacBrokerWarrantyWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacBrokerWarrantyWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacBrokerWarrantyWithinTolerance3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacBrokerWarrantyWithinTolerance4(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

