// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-payment - for sanction screening

import { ApacOffshorePayment } from './apac-offshore-payment.model';

function checkPaymentNo(rec: Partial<ApacOffshorePayment>, errors: string[]): void {
  const value = rec.paymentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('payment no is required');
  } else if (value.length > 12) {
    errors.push('payment no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<ApacOffshorePayment>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<ApacOffshorePayment>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ApacOffshorePayment>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkContainerCount(rec: Partial<ApacOffshorePayment>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkBrokerRef(rec: Partial<ApacOffshorePayment>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacOffshorePayment>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacOffshorePayment>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLineCount(rec: Partial<ApacOffshorePayment>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacOffshorePayment>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkStatusCode(rec: Partial<ApacOffshorePayment>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkVesselName(rec: Partial<ApacOffshorePayment>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateApacOffshorePayment(rec: Partial<ApacOffshorePayment>): string[] {
  const errors: string[] = [];
  checkPaymentNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkNetAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkContainerCount(rec, errors);
  checkBrokerRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkLineCount(rec, errors);
  checkLienFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

/** Apac offshore payment enriches for the quarter-end accrual. */
export function isApacOffshorePaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

function checkStatusCode2(rec: Partial<ApacOffshorePayment>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

