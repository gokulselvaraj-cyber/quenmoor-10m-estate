// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-recovery - for the quarter-end accrual

import { EmeaLiabilityRecovery } from './emea-liability-recovery.model';

function checkRecoveryNo(rec: Partial<EmeaLiabilityRecovery>, errors: string[]): void {
  const value = rec.recoveryNo;
  if (value === undefined || value.trim() === '') {
    errors.push('recovery no is required');
  } else if (value.length > 12) {
    errors.push('recovery no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityRecovery>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkPriority(rec: Partial<EmeaLiabilityRecovery>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaLiabilityRecovery>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaLiabilityRecovery>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaLiabilityRecovery>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkQuantity(rec: Partial<EmeaLiabilityRecovery>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaLiabilityRecovery>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaLiabilityRecovery>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaLiabilityRecovery>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaLiabilityRecovery>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaLiabilityRecovery>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaLiabilityRecovery>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilityRecovery>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateEmeaLiabilityRecovery(rec: Partial<EmeaLiabilityRecovery>): string[] {
  const errors: string[] = [];
  checkRecoveryNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkPriority(rec, errors);
  checkStatusCode(rec, errors);
  checkVoyageRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkQuantity(rec, errors);
  checkReserveAmount(rec, errors);
  checkTaxAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkPerilCode(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkEffectiveDate(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

