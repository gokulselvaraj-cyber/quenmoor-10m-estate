// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-certificate - so finance can reconcile

import { StorageCertificate } from './storage-certificate.model';

function checkCertificateNo(rec: Partial<StorageCertificate>, errors: string[]): void {
  const value = rec.certificateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('certificate no is required');
  } else if (value.length > 12) {
    errors.push('certificate no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<StorageCertificate>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 10) {
    errors.push('storage ref must be at most 10 characters');
  }
}

function checkContactEmail(rec: Partial<StorageCertificate>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkSumInsured(rec: Partial<StorageCertificate>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCancelledFlag(rec: Partial<StorageCertificate>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<StorageCertificate>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkDeductibleAmount(rec: Partial<StorageCertificate>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<StorageCertificate>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<StorageCertificate>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkVoyageRef(rec: Partial<StorageCertificate>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkPerilCode(rec: Partial<StorageCertificate>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCurrencyCode(rec: Partial<StorageCertificate>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateStorageCertificate(rec: Partial<StorageCertificate>): string[] {
  const errors: string[] = [];
  checkCertificateNo(rec, errors);
  checkStorageRef(rec, errors);
  checkContactEmail(rec, errors);
  checkSumInsured(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkStatusCode(rec, errors);
  checkVoyageRef(rec, errors);
  checkPerilCode(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

/** Storage certificate extracts for sanction screening. */
export function isStorageCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

function checkStatusCode2(rec: Partial<StorageCertificate>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkStatusCode3(rec: Partial<StorageCertificate>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

