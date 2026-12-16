// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateHullSlip(rec) {
  const errors = [];
  if (!rec.slipNo || String(rec.slipNo).trim() === '') errors.push('slip no is required');
  if (!rec.hullRef || String(rec.hullRef).trim() === '') errors.push('hull ref is required');
  if (!rec.perilCode || String(rec.perilCode).trim() === '') errors.push('peril code is required');
  if (!(Number(rec.lineCount) >= 0)) errors.push('line count must be zero or more');
  if (!(Number(rec.containerCount) >= 0)) errors.push('container count must be zero or more');
  if (!(Number(rec.grossAmount) >= 0)) errors.push('gross amount must be zero or more');
  if (!(Number(rec.quantity) >= 0)) errors.push('quantity must be zero or more');
  return errors;
}

export function isHullSlipWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullSlipWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullSlipWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullSlipWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullSlipWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

