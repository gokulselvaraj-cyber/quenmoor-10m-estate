// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateApacTransitCurrency(rec) {
  const errors = [];
  if (!rec.currencyNo || String(rec.currencyNo).trim() === '') errors.push('currency no is required');
  if (!rec.transitRef || String(rec.transitRef).trim() === '') errors.push('transit ref is required');
  if (!rec.perilCode || String(rec.perilCode).trim() === '') errors.push('peril code is required');
  if (!rec.currencyCode || String(rec.currencyCode).trim() === '') errors.push('currency code is required');
  if (!rec.surveyorRef || String(rec.surveyorRef).trim() === '') errors.push('surveyor ref is required');
  if (!(Number(rec.grossAmount) >= 0)) errors.push('gross amount must be zero or more');
  if (!(Number(rec.containerCount) >= 0)) errors.push('container count must be zero or more');
  return errors;
}

export function isApacTransitCurrencyWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacTransitCurrencyWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacTransitCurrencyWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacTransitCurrencyWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacTransitCurrencyWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

