// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-ledger - when the vessel changes flag

import { OffshoreLedger } from './offshore-ledger.model';

function checkLedgerNo(rec: Partial<OffshoreLedger>, errors: string[]): void {
  const value = rec.ledgerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('ledger no is required');
  } else if (value.length > 12) {
    errors.push('ledger no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<OffshoreLedger>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkLienFlag(rec: Partial<OffshoreLedger>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkDeductibleAmount(rec: Partial<OffshoreLedger>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkReserveAmount(rec: Partial<OffshoreLedger>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCargoClass(rec: Partial<OffshoreLedger>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkContainerCount(rec: Partial<OffshoreLedger>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkBrokerRef(rec: Partial<OffshoreLedger>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkUpdatedTs(rec: Partial<OffshoreLedger>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPriority(rec: Partial<OffshoreLedger>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkInsuredName(rec: Partial<OffshoreLedger>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateOffshoreLedger(rec: Partial<OffshoreLedger>): string[] {
  const errors: string[] = [];
  checkLedgerNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkLienFlag(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkReserveAmount(rec, errors);
  checkCargoClass(rec, errors);
  checkContainerCount(rec, errors);
  checkBrokerRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPriority(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

