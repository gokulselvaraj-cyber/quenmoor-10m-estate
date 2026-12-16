// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-port - for the claims handler queue

import { EmeaProjectPort } from './emea-project-port.model';

function checkPortNo(rec: Partial<EmeaProjectPort>, errors: string[]): void {
  const value = rec.portNo;
  if (value === undefined || value.trim() === '') {
    errors.push('port no is required');
  } else if (value.length > 12) {
    errors.push('port no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<EmeaProjectPort>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 10) {
    errors.push('project ref must be at most 10 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaProjectPort>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaProjectPort>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCargoClass(rec: Partial<EmeaProjectPort>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkRemarks(rec: Partial<EmeaProjectPort>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaProjectPort>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<EmeaProjectPort>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkRatePct(rec: Partial<EmeaProjectPort>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaProjectPort>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaProjectPort>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaProjectPort>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaProjectPort>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

export function validateEmeaProjectPort(rec: Partial<EmeaProjectPort>): string[] {
  const errors: string[] = [];
  checkPortNo(rec, errors);
  checkProjectRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCargoClass(rec, errors);
  checkRemarks(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCountryCode(rec, errors);
  checkRatePct(rec, errors);
  checkNetAmount(rec, errors);
  checkCreatedBy(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCreatedTs(rec, errors);
  return errors;
}

