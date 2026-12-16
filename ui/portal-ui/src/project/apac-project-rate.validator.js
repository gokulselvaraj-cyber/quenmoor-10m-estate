// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateApacProjectRate(rec) {
  const errors = [];
  if (!rec.rateNo || String(rec.rateNo).trim() === '') errors.push('rate no is required');
  if (!rec.projectRef || String(rec.projectRef).trim() === '') errors.push('project ref is required');
  if (!rec.portOfDischarge || String(rec.portOfDischarge).trim() === '') errors.push('port of discharge is required');
  if (!(Number(rec.deductibleAmount) >= 0)) errors.push('deductible amount must be zero or more');
  if (!rec.contactEmail || String(rec.contactEmail).trim() === '') errors.push('contact email is required');
  return errors;
}

export function isApacProjectRateWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacProjectRateWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacProjectRateWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

