// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-certificate - when the vessel changes flag

import { ApacHullCertificate } from './apac-hull-certificate.model';

function checkCertificateNo(rec: Partial<ApacHullCertificate>, errors: string[]): void {
  const value = rec.certificateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('certificate no is required');
  } else if (value.length > 12) {
    errors.push('certificate no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<ApacHullCertificate>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkQuantity(rec: Partial<ApacHullCertificate>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkEffectiveDate(rec: Partial<ApacHullCertificate>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<ApacHullCertificate>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCancelledFlag(rec: Partial<ApacHullCertificate>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<ApacHullCertificate>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacHullCertificate>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacHullCertificate>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkExpiryDate(rec: Partial<ApacHullCertificate>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkInsuredName(rec: Partial<ApacHullCertificate>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkSumInsured(rec: Partial<ApacHullCertificate>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ApacHullCertificate>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

export function validateApacHullCertificate(rec: Partial<ApacHullCertificate>): string[] {
  const errors: string[] = [];
  checkCertificateNo(rec, errors);
  checkHullRef(rec, errors);
  checkQuantity(rec, errors);
  checkEffectiveDate(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCurrencyCode(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkExpiryDate(rec, errors);
  checkInsuredName(rec, errors);
  checkSumInsured(rec, errors);
  checkSurveyorRef(rec, errors);
  return errors;
}

