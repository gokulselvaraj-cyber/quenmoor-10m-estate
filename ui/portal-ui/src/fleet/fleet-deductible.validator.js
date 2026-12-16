// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateFleetDeductible(rec) {
  const errors = [];
  if (!rec.deductibleNo || String(rec.deductibleNo).trim() === '') errors.push('deductible no is required');
  if (!rec.fleetRef || String(rec.fleetRef).trim() === '') errors.push('fleet ref is required');
  if (!(Number(rec.sumInsured) >= 0)) errors.push('sum insured must be zero or more');
  if (!(Number(rec.ratePct) >= 0)) errors.push('rate pct must be zero or more');
  if (!rec.cargoClass || String(rec.cargoClass).trim() === '') errors.push('cargo class is required');
  if (!(Number(rec.lineCount) >= 0)) errors.push('line count must be zero or more');
  if (!(Number(rec.quantity) >= 0)) errors.push('quantity must be zero or more');
  if (!rec.vesselName || String(rec.vesselName).trim() === '') errors.push('vessel name is required');
  return errors;
}

export function isFleetDeductibleWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetDeductibleWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetDeductibleWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetDeductibleWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetDeductibleWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

