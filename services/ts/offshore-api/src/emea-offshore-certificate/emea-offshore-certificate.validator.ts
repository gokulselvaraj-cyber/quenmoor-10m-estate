// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-certificate - after the broker amends the slip

import { EmeaOffshoreCertificate } from './emea-offshore-certificate.model';

function checkCertificateNo(rec: Partial<EmeaOffshoreCertificate>, errors: string[]): void {
  const value = rec.certificateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('certificate no is required');
  } else if (value.length > 12) {
    errors.push('certificate no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreCertificate>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaOffshoreCertificate>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<EmeaOffshoreCertificate>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaOffshoreCertificate>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkLineCount(rec: Partial<EmeaOffshoreCertificate>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaOffshoreCertificate>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaOffshoreCertificate>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkVesselName(rec: Partial<EmeaOffshoreCertificate>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateEmeaOffshoreCertificate(rec: Partial<EmeaOffshoreCertificate>): string[] {
  const errors: string[] = [];
  checkCertificateNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkStatusCode(rec, errors);
  checkLienFlag(rec, errors);
  checkLineCount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkApprovedFlag(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

