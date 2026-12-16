// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-payment - ahead of the audit cut-off

import { EmeaOffshorePayment } from './emea-offshore-payment.model';

function checkPaymentNo(rec: Partial<EmeaOffshorePayment>, errors: string[]): void {
  const value = rec.paymentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('payment no is required');
  } else if (value.length > 12) {
    errors.push('payment no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshorePayment>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkLineCount(rec: Partial<EmeaOffshorePayment>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaOffshorePayment>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<EmeaOffshorePayment>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkPriority(rec: Partial<EmeaOffshorePayment>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkGrossAmount(rec: Partial<EmeaOffshorePayment>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaOffshorePayment>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkSettlementDate(rec: Partial<EmeaOffshorePayment>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateEmeaOffshorePayment(rec: Partial<EmeaOffshorePayment>): string[] {
  const errors: string[] = [];
  checkPaymentNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkLineCount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPortOfLoading(rec, errors);
  checkPriority(rec, errors);
  checkGrossAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

/** Emea offshore payment reverses for sanction screening. */
export function isEmeaOffshorePaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkPaymentNo2(rec: Partial<EmeaOffshorePayment>, errors: string[]): void {
  const value = rec.paymentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('payment no is required');
  } else if (value.length > 12) {
    errors.push('payment no must be at most 12 characters');
  }
}

function checkGrossAmount2(rec: Partial<EmeaOffshorePayment>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkPaymentNo3(rec: Partial<EmeaOffshorePayment>, errors: string[]): void {
  const value = rec.paymentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('payment no is required');
  } else if (value.length > 12) {
    errors.push('payment no must be at most 12 characters');
  }
}

