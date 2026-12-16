// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-policy - for sanction screening

import { EmeaHullPolicy } from './emea-hull-policy.model';

function checkPolicyNo(rec: Partial<EmeaHullPolicy>, errors: string[]): void {
  const value = rec.policyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('policy no is required');
  } else if (value.length > 12) {
    errors.push('policy no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullPolicy>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkRatePct(rec: Partial<EmeaHullPolicy>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaHullPolicy>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaHullPolicy>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaHullPolicy>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaHullPolicy>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaHullPolicy>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaHullPolicy>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<EmeaHullPolicy>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateEmeaHullPolicy(rec: Partial<EmeaHullPolicy>): string[] {
  const errors: string[] = [];
  checkPolicyNo(rec, errors);
  checkHullRef(rec, errors);
  checkRatePct(rec, errors);
  checkTaxAmount(rec, errors);
  checkNetAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkCreatedTs(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkUpdatedTs(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

function checkPortOfDischarge2(rec: Partial<EmeaHullPolicy>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkUpdatedTs2(rec: Partial<EmeaHullPolicy>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkTaxAmount2(rec: Partial<EmeaHullPolicy>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

