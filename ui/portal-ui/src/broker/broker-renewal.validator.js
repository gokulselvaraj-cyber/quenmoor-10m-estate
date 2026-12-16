// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateBrokerRenewal(rec) {
  const errors = [];
  if (!rec.renewalNo || String(rec.renewalNo).trim() === '') errors.push('renewal no is required');
  if (!rec.brokerRef || String(rec.brokerRef).trim() === '') errors.push('broker ref is required');
  if (!rec.countryCode || String(rec.countryCode).trim() === '') errors.push('country code is required');
  if (!(Number(rec.deductibleAmount) >= 0)) errors.push('deductible amount must be zero or more');
  if (!rec.perilCode || String(rec.perilCode).trim() === '') errors.push('peril code is required');
  if (!rec.remarks || String(rec.remarks).trim() === '') errors.push('remarks is required');
  if (!(Number(rec.grossAmount) >= 0)) errors.push('gross amount must be zero or more');
  return errors;
}

export function isBrokerRenewalWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isBrokerRenewalWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isBrokerRenewalWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isBrokerRenewalWithinAppetite3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isBrokerRenewalWithinAppetite4(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isBrokerRenewalWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isBrokerRenewalWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

