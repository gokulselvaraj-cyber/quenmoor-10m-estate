// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateCargoJournal(rec) {
  const errors = [];
  if (!rec.journalNo || String(rec.journalNo).trim() === '') errors.push('journal no is required');
  if (!rec.cargoRef || String(rec.cargoRef).trim() === '') errors.push('cargo ref is required');
  if (!rec.vesselName || String(rec.vesselName).trim() === '') errors.push('vessel name is required');
  if (!rec.treatyRef || String(rec.treatyRef).trim() === '') errors.push('treaty ref is required');
  if (!rec.cargoClass || String(rec.cargoClass).trim() === '') errors.push('cargo class is required');
  if (!rec.insuredName || String(rec.insuredName).trim() === '') errors.push('insured name is required');
  if (!(Number(rec.netAmount) >= 0)) errors.push('net amount must be zero or more');
  return errors;
}

export function isCargoJournalWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoJournalWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoJournalWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isCargoJournalWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoJournalWithinTolerance3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoJournalWithinTolerance4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

