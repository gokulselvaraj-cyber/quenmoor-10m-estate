// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateEmeaReinsuranceSlip(rec) {
  const errors = [];
  if (!rec.slipNo || String(rec.slipNo).trim() === '') errors.push('slip no is required');
  if (!rec.reinsuranceRef || String(rec.reinsuranceRef).trim() === '') errors.push('reinsurance ref is required');
  if (!rec.countryCode || String(rec.countryCode).trim() === '') errors.push('country code is required');
  if (!(Number(rec.lineCount) >= 0)) errors.push('line count must be zero or more');
  if (!(Number(rec.reserveAmount) >= 0)) errors.push('reserve amount must be zero or more');
  if (!rec.portOfDischarge || String(rec.portOfDischarge).trim() === '') errors.push('port of discharge is required');
  if (!rec.createdBy || String(rec.createdBy).trim() === '') errors.push('created by is required');
  if (!(Number(rec.quantity) >= 0)) errors.push('quantity must be zero or more');
  return errors;
}

export function isEmeaReinsuranceSlipWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaReinsuranceSlipWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaReinsuranceSlipWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

