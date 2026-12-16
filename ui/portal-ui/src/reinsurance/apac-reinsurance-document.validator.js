// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateApacReinsuranceDocument(rec) {
  const errors = [];
  if (!rec.documentNo || String(rec.documentNo).trim() === '') errors.push('document no is required');
  if (!rec.reinsuranceRef || String(rec.reinsuranceRef).trim() === '') errors.push('reinsurance ref is required');
  if (!rec.vesselName || String(rec.vesselName).trim() === '') errors.push('vessel name is required');
  if (!rec.treatyRef || String(rec.treatyRef).trim() === '') errors.push('treaty ref is required');
  if (!(Number(rec.reserveAmount) >= 0)) errors.push('reserve amount must be zero or more');
  if (!(Number(rec.grossAmount) >= 0)) errors.push('gross amount must be zero or more');
  return errors;
}

export function isApacReinsuranceDocumentWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacReinsuranceDocumentWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacReinsuranceDocumentWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacReinsuranceDocumentWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

