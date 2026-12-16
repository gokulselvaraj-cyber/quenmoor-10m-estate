// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-incident - when the vessel changes flag

import { ApacInlandIncident } from './apac-inland-incident.model';

function checkIncidentNo(rec: Partial<ApacInlandIncident>, errors: string[]): void {
  const value = rec.incidentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('incident no is required');
  } else if (value.length > 12) {
    errors.push('incident no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<ApacInlandIncident>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 12) {
    errors.push('inland ref must be at most 12 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacInlandIncident>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkLineCount(rec: Partial<ApacInlandIncident>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkNetAmount(rec: Partial<ApacInlandIncident>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkRatePct(rec: Partial<ApacInlandIncident>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacInlandIncident>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkRemarks(rec: Partial<ApacInlandIncident>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacInlandIncident>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<ApacInlandIncident>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkContainerCount(rec: Partial<ApacInlandIncident>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkCargoClass(rec: Partial<ApacInlandIncident>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkStatusCode(rec: Partial<ApacInlandIncident>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacInlandIncident>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateApacInlandIncident(rec: Partial<ApacInlandIncident>): string[] {
  const errors: string[] = [];
  checkIncidentNo(rec, errors);
  checkInlandRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkLineCount(rec, errors);
  checkNetAmount(rec, errors);
  checkRatePct(rec, errors);
  checkCurrencyCode(rec, errors);
  checkRemarks(rec, errors);
  checkCreatedTs(rec, errors);
  checkPortOfLoading(rec, errors);
  checkContainerCount(rec, errors);
  checkCargoClass(rec, errors);
  checkStatusCode(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

