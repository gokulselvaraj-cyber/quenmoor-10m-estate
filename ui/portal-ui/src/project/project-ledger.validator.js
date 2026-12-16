// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateProjectLedger(rec) {
  const errors = [];
  if (!rec.ledgerNo || String(rec.ledgerNo).trim() === '') errors.push('ledger no is required');
  if (!rec.projectRef || String(rec.projectRef).trim() === '') errors.push('project ref is required');
  if (!rec.currencyCode || String(rec.currencyCode).trim() === '') errors.push('currency code is required');
  if (!rec.cargoClass || String(rec.cargoClass).trim() === '') errors.push('cargo class is required');
  if (!(Number(rec.lineCount) >= 0)) errors.push('line count must be zero or more');
  if (!(Number(rec.sumInsured) >= 0)) errors.push('sum insured must be zero or more');
  if (!rec.remarks || String(rec.remarks).trim() === '') errors.push('remarks is required');
  return errors;
}

export function isProjectLedgerWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectLedgerWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectLedgerWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectLedgerWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectLedgerWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectLedgerWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

