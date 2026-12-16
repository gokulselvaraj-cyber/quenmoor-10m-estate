// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-payment - once the treaty year rolls over

import { ApacBrokerPayment } from './apac-broker-payment.model';

function checkPaymentNo(rec: Partial<ApacBrokerPayment>, errors: string[]): void {
  const value = rec.paymentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('payment no is required');
  } else if (value.length > 12) {
    errors.push('payment no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerPayment>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkPerilCode(rec: Partial<ApacBrokerPayment>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkInsuredName(rec: Partial<ApacBrokerPayment>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacBrokerPayment>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<ApacBrokerPayment>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacBrokerPayment>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkNetAmount(rec: Partial<ApacBrokerPayment>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacBrokerPayment>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateApacBrokerPayment(rec: Partial<ApacBrokerPayment>): string[] {
  const errors: string[] = [];
  checkPaymentNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkPerilCode(rec, errors);
  checkInsuredName(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCargoClass(rec, errors);
  checkApprovedFlag(rec, errors);
  checkNetAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

function checkApprovedFlag2(rec: Partial<ApacBrokerPayment>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCargoClass2(rec: Partial<ApacBrokerPayment>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkInsuredName2(rec: Partial<ApacBrokerPayment>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

