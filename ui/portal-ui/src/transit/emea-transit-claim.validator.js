// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateEmeaTransitClaim(rec) {
  const errors = [];
  if (!rec.claimNo || String(rec.claimNo).trim() === '') errors.push('claim no is required');
  if (!rec.transitRef || String(rec.transitRef).trim() === '') errors.push('transit ref is required');
  if (!rec.treatyRef || String(rec.treatyRef).trim() === '') errors.push('treaty ref is required');
  if (!(Number(rec.sumInsured) >= 0)) errors.push('sum insured must be zero or more');
  if (!(Number(rec.taxAmount) >= 0)) errors.push('tax amount must be zero or more');
  if (!rec.portOfDischarge || String(rec.portOfDischarge).trim() === '') errors.push('port of discharge is required');
  if (!(Number(rec.grossWeightKg) >= 0)) errors.push('gross weight kg must be zero or more');
  return errors;
}

export function isEmeaTransitClaimWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaTransitClaimWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaTransitClaimWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaTransitClaimWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaTransitClaimWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

