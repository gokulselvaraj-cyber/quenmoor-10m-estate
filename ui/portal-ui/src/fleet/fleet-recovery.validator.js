// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateFleetRecovery(rec) {
  const errors = [];
  if (!rec.recoveryNo || String(rec.recoveryNo).trim() === '') errors.push('recovery no is required');
  if (!rec.fleetRef || String(rec.fleetRef).trim() === '') errors.push('fleet ref is required');
  if (!(Number(rec.lineCount) >= 0)) errors.push('line count must be zero or more');
  if (!(Number(rec.ratePct) >= 0)) errors.push('rate pct must be zero or more');
  if (!rec.brokerRef || String(rec.brokerRef).trim() === '') errors.push('broker ref is required');
  if (!rec.createdBy || String(rec.createdBy).trim() === '') errors.push('created by is required');
  return errors;
}

export function isFleetRecoveryWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetRecoveryWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetRecoveryWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetRecoveryWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

