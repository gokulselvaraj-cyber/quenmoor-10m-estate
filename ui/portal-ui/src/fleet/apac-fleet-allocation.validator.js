// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateApacFleetAllocation(rec) {
  const errors = [];
  if (!rec.allocationNo || String(rec.allocationNo).trim() === '') errors.push('allocation no is required');
  if (!rec.fleetRef || String(rec.fleetRef).trim() === '') errors.push('fleet ref is required');
  if (!rec.statusCode || String(rec.statusCode).trim() === '') errors.push('status code is required');
  if (!rec.brokerRef || String(rec.brokerRef).trim() === '') errors.push('broker ref is required');
  if (!(Number(rec.taxAmount) >= 0)) errors.push('tax amount must be zero or more');
  if (!(Number(rec.lineCount) >= 0)) errors.push('line count must be zero or more');
  return errors;
}

export function isApacFleetAllocationWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacFleetAllocationWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacFleetAllocationWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetAllocationWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetAllocationWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetAllocationWithinLimit3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetAllocationWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacFleetAllocationWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

