// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-binder - once the treaty year rolls over

import { ApacReinsuranceBinder } from './apac-reinsurance-binder.model';

function checkBinderNo(rec: Partial<ApacReinsuranceBinder>, errors: string[]): void {
  const value = rec.binderNo;
  if (value === undefined || value.trim() === '') {
    errors.push('binder no is required');
  } else if (value.length > 12) {
    errors.push('binder no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceBinder>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacReinsuranceBinder>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<ApacReinsuranceBinder>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkContainerCount(rec: Partial<ApacReinsuranceBinder>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacReinsuranceBinder>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkPriority(rec: Partial<ApacReinsuranceBinder>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkTaxAmount(rec: Partial<ApacReinsuranceBinder>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkLineCount(rec: Partial<ApacReinsuranceBinder>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkNetAmount(rec: Partial<ApacReinsuranceBinder>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ApacReinsuranceBinder>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateApacReinsuranceBinder(rec: Partial<ApacReinsuranceBinder>): string[] {
  const errors: string[] = [];
  checkBinderNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkCountryCode(rec, errors);
  checkContainerCount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkPriority(rec, errors);
  checkTaxAmount(rec, errors);
  checkLineCount(rec, errors);
  checkNetAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

