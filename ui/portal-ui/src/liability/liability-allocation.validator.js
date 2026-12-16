// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateLiabilityAllocation(rec) {
  const errors = [];
  if (!rec.allocationNo || String(rec.allocationNo).trim() === '') errors.push('allocation no is required');
  if (!rec.liabilityRef || String(rec.liabilityRef).trim() === '') errors.push('liability ref is required');
  if (!rec.brokerRef || String(rec.brokerRef).trim() === '') errors.push('broker ref is required');
  if (!(Number(rec.quantity) >= 0)) errors.push('quantity must be zero or more');
  if (!rec.contactEmail || String(rec.contactEmail).trim() === '') errors.push('contact email is required');
  return errors;
}

export function isLiabilityAllocationWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityAllocationWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isLiabilityAllocationWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isLiabilityAllocationWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityAllocationWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

