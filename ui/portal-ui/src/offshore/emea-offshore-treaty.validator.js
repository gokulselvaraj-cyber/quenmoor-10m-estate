// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateEmeaOffshoreTreaty(rec) {
  const errors = [];
  if (!rec.treatyNo || String(rec.treatyNo).trim() === '') errors.push('treaty no is required');
  if (!rec.offshoreRef || String(rec.offshoreRef).trim() === '') errors.push('offshore ref is required');
  if (!(Number(rec.priority) >= 0)) errors.push('priority must be zero or more');
  if (!rec.brokerRef || String(rec.brokerRef).trim() === '') errors.push('broker ref is required');
  if (!rec.countryCode || String(rec.countryCode).trim() === '') errors.push('country code is required');
  if (!rec.perilCode || String(rec.perilCode).trim() === '') errors.push('peril code is required');
  return errors;
}

export function isEmeaOffshoreTreatyWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreTreatyWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreTreatyWithinLimit3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreTreatyWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaOffshoreTreatyWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaOffshoreTreatyWithinLimit4(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaOffshoreTreatyWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreTreatyWithinLimit5(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaOffshoreTreatyWithinLimit6(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

