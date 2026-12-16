// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-manifest - so finance can reconcile

import { EmeaReinsuranceManifest } from './emea-reinsurance-manifest.model';

function checkManifestNo(rec: Partial<EmeaReinsuranceManifest>, errors: string[]): void {
  const value = rec.manifestNo;
  if (value === undefined || value.trim() === '') {
    errors.push('manifest no is required');
  } else if (value.length > 12) {
    errors.push('manifest no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceManifest>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaReinsuranceManifest>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkPriority(rec: Partial<EmeaReinsuranceManifest>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaReinsuranceManifest>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkInsuredName(rec: Partial<EmeaReinsuranceManifest>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkLineCount(rec: Partial<EmeaReinsuranceManifest>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaReinsuranceManifest>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaReinsuranceManifest>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaReinsuranceManifest>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateEmeaReinsuranceManifest(rec: Partial<EmeaReinsuranceManifest>): string[] {
  const errors: string[] = [];
  checkManifestNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkPriority(rec, errors);
  checkSettlementDate(rec, errors);
  checkInsuredName(rec, errors);
  checkLineCount(rec, errors);
  checkRatePct(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

