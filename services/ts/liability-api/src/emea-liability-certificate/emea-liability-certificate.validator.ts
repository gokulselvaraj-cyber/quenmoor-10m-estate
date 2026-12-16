// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-certificate - ahead of the audit cut-off

import { EmeaLiabilityCertificate } from './emea-liability-certificate.model';

function checkCertificateNo(rec: Partial<EmeaLiabilityCertificate>, errors: string[]): void {
  const value = rec.certificateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('certificate no is required');
  } else if (value.length > 12) {
    errors.push('certificate no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityCertificate>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaLiabilityCertificate>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkStatusCode(rec: Partial<EmeaLiabilityCertificate>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaLiabilityCertificate>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaLiabilityCertificate>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaLiabilityCertificate>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<EmeaLiabilityCertificate>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkLineCount(rec: Partial<EmeaLiabilityCertificate>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkGrossAmount(rec: Partial<EmeaLiabilityCertificate>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaLiabilityCertificate>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkInsuredName(rec: Partial<EmeaLiabilityCertificate>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateEmeaLiabilityCertificate(rec: Partial<EmeaLiabilityCertificate>): string[] {
  const errors: string[] = [];
  checkCertificateNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCurrencyCode(rec, errors);
  checkExpiryDate(rec, errors);
  checkContactEmail(rec, errors);
  checkLineCount(rec, errors);
  checkGrossAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

