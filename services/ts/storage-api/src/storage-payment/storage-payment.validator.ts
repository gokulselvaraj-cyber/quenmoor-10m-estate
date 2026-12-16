// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-payment - ahead of the audit cut-off

import { StoragePayment } from './storage-payment.model';

function checkPaymentNo(rec: Partial<StoragePayment>, errors: string[]): void {
  const value = rec.paymentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('payment no is required');
  } else if (value.length > 12) {
    errors.push('payment no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StoragePayment>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<StoragePayment>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCreatedTs(rec: Partial<StoragePayment>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkInsuredName(rec: Partial<StoragePayment>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkNetAmount(rec: Partial<StoragePayment>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<StoragePayment>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<StoragePayment>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkBrokerRef(rec: Partial<StoragePayment>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkExpiryDate(rec: Partial<StoragePayment>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<StoragePayment>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCargoClass(rec: Partial<StoragePayment>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkContactEmail(rec: Partial<StoragePayment>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkLienFlag(rec: Partial<StoragePayment>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateStoragePayment(rec: Partial<StoragePayment>): string[] {
  const errors: string[] = [];
  checkPaymentNo(rec, errors);
  checkStorageRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkInsuredName(rec, errors);
  checkNetAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCurrencyCode(rec, errors);
  checkBrokerRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkRatePct(rec, errors);
  checkCargoClass(rec, errors);
  checkContactEmail(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

