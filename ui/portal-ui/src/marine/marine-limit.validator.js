// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateMarineLimit(rec) {
  const errors = [];
  if (!rec.limitNo || String(rec.limitNo).trim() === '') errors.push('limit no is required');
  if (!rec.marineRef || String(rec.marineRef).trim() === '') errors.push('marine ref is required');
  if (!rec.portOfLoading || String(rec.portOfLoading).trim() === '') errors.push('port of loading is required');
  if (!rec.brokerRef || String(rec.brokerRef).trim() === '') errors.push('broker ref is required');
  if (!rec.treatyRef || String(rec.treatyRef).trim() === '') errors.push('treaty ref is required');
  if (!rec.remarks || String(rec.remarks).trim() === '') errors.push('remarks is required');
  if (!rec.countryCode || String(rec.countryCode).trim() === '') errors.push('country code is required');
  return errors;
}

export function isMarineLimitWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineLimitWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineLimitWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isMarineLimitWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineLimitWithinAppetite3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

