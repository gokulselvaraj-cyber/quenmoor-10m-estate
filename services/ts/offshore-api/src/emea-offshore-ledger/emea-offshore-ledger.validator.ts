// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-ledger - when the vessel changes flag

import { EmeaOffshoreLedger } from './emea-offshore-ledger.model';

function checkLedgerNo(rec: Partial<EmeaOffshoreLedger>, errors: string[]): void {
  const value = rec.ledgerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('ledger no is required');
  } else if (value.length > 12) {
    errors.push('ledger no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreLedger>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaOffshoreLedger>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaOffshoreLedger>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaOffshoreLedger>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaOffshoreLedger>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaOffshoreLedger>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkLineCount(rec: Partial<EmeaOffshoreLedger>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkPriority(rec: Partial<EmeaOffshoreLedger>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaOffshoreLedger>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

export function validateEmeaOffshoreLedger(rec: Partial<EmeaOffshoreLedger>): string[] {
  const errors: string[] = [];
  checkLedgerNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkCargoClass(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkSumInsured(rec, errors);
  checkTreatyRef(rec, errors);
  checkInsuredName(rec, errors);
  checkLineCount(rec, errors);
  checkPriority(rec, errors);
  checkContainerCount(rec, errors);
  return errors;
}

