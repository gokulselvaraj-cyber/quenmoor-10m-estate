// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateApacInlandTreaty(rec) {
  const errors = [];
  if (!rec.treatyNo || String(rec.treatyNo).trim() === '') errors.push('treaty no is required');
  if (!rec.inlandRef || String(rec.inlandRef).trim() === '') errors.push('inland ref is required');
  if (!rec.treatyRef || String(rec.treatyRef).trim() === '') errors.push('treaty ref is required');
  if (!rec.currencyCode || String(rec.currencyCode).trim() === '') errors.push('currency code is required');
  if (!(Number(rec.deductibleAmount) >= 0)) errors.push('deductible amount must be zero or more');
  if (!(Number(rec.lineCount) >= 0)) errors.push('line count must be zero or more');
  if (!(Number(rec.priority) >= 0)) errors.push('priority must be zero or more');
  if (!rec.statusCode || String(rec.statusCode).trim() === '') errors.push('status code is required');
  return errors;
}

export function isApacInlandTreatyWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacInlandTreatyWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacInlandTreatyWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacInlandTreatyWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacInlandTreatyWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

