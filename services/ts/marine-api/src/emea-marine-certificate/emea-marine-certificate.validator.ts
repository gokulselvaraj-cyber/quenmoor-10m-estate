// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-certificate - ahead of the audit cut-off

import { EmeaMarineCertificate } from './emea-marine-certificate.model';

function checkCertificateNo(rec: Partial<EmeaMarineCertificate>, errors: string[]): void {
  const value = rec.certificateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('certificate no is required');
  } else if (value.length > 12) {
    errors.push('certificate no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineCertificate>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaMarineCertificate>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkVesselName(rec: Partial<EmeaMarineCertificate>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkLineCount(rec: Partial<EmeaMarineCertificate>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaMarineCertificate>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaMarineCertificate>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaMarineCertificate>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<EmeaMarineCertificate>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<EmeaMarineCertificate>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateEmeaMarineCertificate(rec: Partial<EmeaMarineCertificate>): string[] {
  const errors: string[] = [];
  checkCertificateNo(rec, errors);
  checkMarineRef(rec, errors);
  checkCargoClass(rec, errors);
  checkVesselName(rec, errors);
  checkLineCount(rec, errors);
  checkStatusCode(rec, errors);
  checkTreatyRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

/** Emea marine certificate validates for sanction screening. */
export function isEmeaMarineCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine certificate reports on for the claims handler queue. */
export function isEmeaMarineCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkApprovedFlag2(rec: Partial<EmeaMarineCertificate>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCurrencyCode2(rec: Partial<EmeaMarineCertificate>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

