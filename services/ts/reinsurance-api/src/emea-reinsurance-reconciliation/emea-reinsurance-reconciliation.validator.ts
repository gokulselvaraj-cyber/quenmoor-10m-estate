// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-reconciliation - when the surveyor report arrives

import { EmeaReinsuranceReconciliation } from './emea-reinsurance-reconciliation.model';

function checkReconciliationNo(rec: Partial<EmeaReinsuranceReconciliation>, errors: string[]): void {
  const value = rec.reconciliationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reconciliation no is required');
  } else if (value.length > 12) {
    errors.push('reconciliation no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceReconciliation>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaReinsuranceReconciliation>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<EmeaReinsuranceReconciliation>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaReinsuranceReconciliation>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaReinsuranceReconciliation>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaReinsuranceReconciliation>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaReinsuranceReconciliation>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkRemarks(rec: Partial<EmeaReinsuranceReconciliation>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaReinsuranceReconciliation>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaReinsuranceReconciliation>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaReinsuranceReconciliation>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaReinsuranceReconciliation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateEmeaReinsuranceReconciliation(rec: Partial<EmeaReinsuranceReconciliation>): string[] {
  const errors: string[] = [];
  checkReconciliationNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCountryCode(rec, errors);
  checkNetAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkCurrencyCode(rec, errors);
  checkStatusCode(rec, errors);
  checkRemarks(rec, errors);
  checkTaxAmount(rec, errors);
  checkVesselName(rec, errors);
  checkSurveyorRef(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

