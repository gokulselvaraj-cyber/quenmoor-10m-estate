// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-certificate - before it reaches the ledger

import { MarineCertificate } from './marine-certificate.model';

function checkCertificateNo(rec: Partial<MarineCertificate>, errors: string[]): void {
  const value = rec.certificateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('certificate no is required');
  } else if (value.length > 12) {
    errors.push('certificate no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<MarineCertificate>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 10) {
    errors.push('marine ref must be at most 10 characters');
  }
}

function checkRemarks(rec: Partial<MarineCertificate>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkExpiryDate(rec: Partial<MarineCertificate>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<MarineCertificate>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkLienFlag(rec: Partial<MarineCertificate>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSurveyorRef(rec: Partial<MarineCertificate>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkTaxAmount(rec: Partial<MarineCertificate>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkInsuredName(rec: Partial<MarineCertificate>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkSettlementDate(rec: Partial<MarineCertificate>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateMarineCertificate(rec: Partial<MarineCertificate>): string[] {
  const errors: string[] = [];
  checkCertificateNo(rec, errors);
  checkMarineRef(rec, errors);
  checkRemarks(rec, errors);
  checkExpiryDate(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkLienFlag(rec, errors);
  checkSurveyorRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

