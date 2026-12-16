// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-reconciliation - for the nightly close

import { EmeaInlandReconciliation } from './emea-inland-reconciliation.model';

function checkReconciliationNo(rec: Partial<EmeaInlandReconciliation>, errors: string[]): void {
  const value = rec.reconciliationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reconciliation no is required');
  } else if (value.length > 12) {
    errors.push('reconciliation no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<EmeaInlandReconciliation>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaInlandReconciliation>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaInlandReconciliation>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaInlandReconciliation>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaInlandReconciliation>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaInlandReconciliation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRemarks(rec: Partial<EmeaInlandReconciliation>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaInlandReconciliation>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaInlandReconciliation>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaInlandReconciliation>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaInlandReconciliation>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaInlandReconciliation>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaInlandReconciliation>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

export function validateEmeaInlandReconciliation(rec: Partial<EmeaInlandReconciliation>): string[] {
  const errors: string[] = [];
  checkReconciliationNo(rec, errors);
  checkInlandRef(rec, errors);
  checkCountryCode(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkLienFlag(rec, errors);
  checkRemarks(rec, errors);
  checkBrokerRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkInsuredName(rec, errors);
  checkCurrencyCode(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

