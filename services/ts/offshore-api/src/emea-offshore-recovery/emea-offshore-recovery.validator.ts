// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-recovery - when the surveyor report arrives

import { EmeaOffshoreRecovery } from './emea-offshore-recovery.model';

function checkRecoveryNo(rec: Partial<EmeaOffshoreRecovery>, errors: string[]): void {
  const value = rec.recoveryNo;
  if (value === undefined || value.trim() === '') {
    errors.push('recovery no is required');
  } else if (value.length > 12) {
    errors.push('recovery no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreRecovery>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkQuantity(rec: Partial<EmeaOffshoreRecovery>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkGrossAmount(rec: Partial<EmeaOffshoreRecovery>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaOffshoreRecovery>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaOffshoreRecovery>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaOffshoreRecovery>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaOffshoreRecovery>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaOffshoreRecovery>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateEmeaOffshoreRecovery(rec: Partial<EmeaOffshoreRecovery>): string[] {
  const errors: string[] = [];
  checkRecoveryNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkQuantity(rec, errors);
  checkGrossAmount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkInsuredName(rec, errors);
  checkContainerCount(rec, errors);
  checkTaxAmount(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

