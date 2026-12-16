// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-hold - ahead of the audit cut-off

import { ApacMarineHold } from './apac-marine-hold.model';

function checkHoldNo(rec: Partial<ApacMarineHold>, errors: string[]): void {
  const value = rec.holdNo;
  if (value === undefined || value.trim() === '') {
    errors.push('hold no is required');
  } else if (value.length > 12) {
    errors.push('hold no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<ApacMarineHold>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacMarineHold>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkEffectiveDate(rec: Partial<ApacMarineHold>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<ApacMarineHold>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkInsuredName(rec: Partial<ApacMarineHold>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacMarineHold>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<ApacMarineHold>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkBrokerRef(rec: Partial<ApacMarineHold>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkStatusCode(rec: Partial<ApacMarineHold>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacMarineHold>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkCountryCode(rec: Partial<ApacMarineHold>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkNetAmount(rec: Partial<ApacMarineHold>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

export function validateApacMarineHold(rec: Partial<ApacMarineHold>): string[] {
  const errors: string[] = [];
  checkHoldNo(rec, errors);
  checkMarineRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkEffectiveDate(rec, errors);
  checkApprovedFlag(rec, errors);
  checkInsuredName(rec, errors);
  checkCreatedTs(rec, errors);
  checkCancelledFlag(rec, errors);
  checkBrokerRef(rec, errors);
  checkStatusCode(rec, errors);
  checkGrossAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkNetAmount(rec, errors);
  return errors;
}

