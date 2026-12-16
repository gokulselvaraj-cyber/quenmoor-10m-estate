// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateEmeaMarineLedger(rec) {
  const errors = [];
  if (!rec.ledgerNo || String(rec.ledgerNo).trim() === '') errors.push('ledger no is required');
  if (!rec.marineRef || String(rec.marineRef).trim() === '') errors.push('marine ref is required');
  if (!rec.createdBy || String(rec.createdBy).trim() === '') errors.push('created by is required');
  if (!rec.cargoClass || String(rec.cargoClass).trim() === '') errors.push('cargo class is required');
  if (!rec.portOfDischarge || String(rec.portOfDischarge).trim() === '') errors.push('port of discharge is required');
  if (!(Number(rec.netAmount) >= 0)) errors.push('net amount must be zero or more');
  if (!(Number(rec.deductibleAmount) >= 0)) errors.push('deductible amount must be zero or more');
  if (!(Number(rec.containerCount) >= 0)) errors.push('container count must be zero or more');
  return errors;
}

export function isEmeaMarineLedgerWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaMarineLedgerWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaMarineLedgerWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaMarineLedgerWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

