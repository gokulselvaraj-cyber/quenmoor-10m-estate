// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-ledger - before it reaches the ledger

import { ApacStorageLedger } from './apac-storage-ledger.model';

function checkLedgerNo(rec: Partial<ApacStorageLedger>, errors: string[]): void {
  const value = rec.ledgerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('ledger no is required');
  } else if (value.length > 12) {
    errors.push('ledger no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<ApacStorageLedger>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacStorageLedger>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<ApacStorageLedger>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacStorageLedger>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacStorageLedger>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ApacStorageLedger>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacStorageLedger>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacStorageLedger>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkSumInsured(rec: Partial<ApacStorageLedger>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacStorageLedger>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<ApacStorageLedger>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkNetAmount(rec: Partial<ApacStorageLedger>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

export function validateApacStorageLedger(rec: Partial<ApacStorageLedger>): string[] {
  const errors: string[] = [];
  checkLedgerNo(rec, errors);
  checkStorageRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkRatePct(rec, errors);
  checkContactEmail(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkTreatyRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkSumInsured(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPerilCode(rec, errors);
  checkNetAmount(rec, errors);
  return errors;
}

