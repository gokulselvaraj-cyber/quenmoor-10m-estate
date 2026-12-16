// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateEmeaInlandSettlement(rec) {
  const errors = [];
  if (!rec.settlementNo || String(rec.settlementNo).trim() === '') errors.push('settlement no is required');
  if (!rec.inlandRef || String(rec.inlandRef).trim() === '') errors.push('inland ref is required');
  if (!(Number(rec.grossAmount) >= 0)) errors.push('gross amount must be zero or more');
  if (!(Number(rec.priority) >= 0)) errors.push('priority must be zero or more');
  if (!(Number(rec.lineCount) >= 0)) errors.push('line count must be zero or more');
  if (!rec.statusCode || String(rec.statusCode).trim() === '') errors.push('status code is required');
  if (!(Number(rec.reserveAmount) >= 0)) errors.push('reserve amount must be zero or more');
  return errors;
}

export function isEmeaInlandSettlementWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaInlandSettlementWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaInlandSettlementWithinLimit3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaInlandSettlementWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaInlandSettlementWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaInlandSettlementWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaInlandSettlementWithinTolerance3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaInlandSettlementWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

