// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-endorsement - for the nightly close

import { ApacOffshoreEndorsement } from './apac-offshore-endorsement.model';

function checkEndorsementNo(rec: Partial<ApacOffshoreEndorsement>, errors: string[]): void {
  const value = rec.endorsementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('endorsement no is required');
  } else if (value.length > 12) {
    errors.push('endorsement no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<ApacOffshoreEndorsement>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkRatePct(rec: Partial<ApacOffshoreEndorsement>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkPortOfLoading(rec: Partial<ApacOffshoreEndorsement>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCountryCode(rec: Partial<ApacOffshoreEndorsement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacOffshoreEndorsement>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkQuantity(rec: Partial<ApacOffshoreEndorsement>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacOffshoreEndorsement>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkRemarks(rec: Partial<ApacOffshoreEndorsement>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacOffshoreEndorsement>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<ApacOffshoreEndorsement>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

export function validateApacOffshoreEndorsement(rec: Partial<ApacOffshoreEndorsement>): string[] {
  const errors: string[] = [];
  checkEndorsementNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkRatePct(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCountryCode(rec, errors);
  checkCreatedTs(rec, errors);
  checkQuantity(rec, errors);
  checkInsuredName(rec, errors);
  checkRemarks(rec, errors);
  checkCreatedBy(rec, errors);
  checkLineCount(rec, errors);
  return errors;
}

