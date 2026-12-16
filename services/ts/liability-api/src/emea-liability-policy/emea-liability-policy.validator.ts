// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-policy - so finance can reconcile

import { EmeaLiabilityPolicy } from './emea-liability-policy.model';

function checkPolicyNo(rec: Partial<EmeaLiabilityPolicy>, errors: string[]): void {
  const value = rec.policyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('policy no is required');
  } else if (value.length > 12) {
    errors.push('policy no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityPolicy>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaLiabilityPolicy>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaLiabilityPolicy>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<EmeaLiabilityPolicy>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaLiabilityPolicy>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaLiabilityPolicy>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaLiabilityPolicy>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaLiabilityPolicy>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkUpdatedTs(rec: Partial<EmeaLiabilityPolicy>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<EmeaLiabilityPolicy>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkStatusCode(rec: Partial<EmeaLiabilityPolicy>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaLiabilityPolicy>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<EmeaLiabilityPolicy>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateEmeaLiabilityPolicy(rec: Partial<EmeaLiabilityPolicy>): string[] {
  const errors: string[] = [];
  checkPolicyNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkNetAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkBrokerRef(rec, errors);
  checkContactEmail(rec, errors);
  checkTaxAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCancelledFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkGrossAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

