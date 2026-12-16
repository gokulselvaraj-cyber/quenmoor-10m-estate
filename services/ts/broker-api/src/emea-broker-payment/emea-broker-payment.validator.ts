// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-payment - for the claims handler queue

import { EmeaBrokerPayment } from './emea-broker-payment.model';

function checkPaymentNo(rec: Partial<EmeaBrokerPayment>, errors: string[]): void {
  const value = rec.paymentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('payment no is required');
  } else if (value.length > 12) {
    errors.push('payment no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerPayment>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaBrokerPayment>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaBrokerPayment>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkDeductibleAmount(rec: Partial<EmeaBrokerPayment>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkPriority(rec: Partial<EmeaBrokerPayment>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaBrokerPayment>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaBrokerPayment>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkLineCount(rec: Partial<EmeaBrokerPayment>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaBrokerPayment>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkGrossAmount(rec: Partial<EmeaBrokerPayment>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaBrokerPayment>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateEmeaBrokerPayment(rec: Partial<EmeaBrokerPayment>): string[] {
  const errors: string[] = [];
  checkPaymentNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkStatusCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkPriority(rec, errors);
  checkTreatyRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkLineCount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkGrossAmount(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

