// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-limit - ahead of the audit cut-off

import { OffshoreLimit } from './offshore-limit.model';

function checkLimitNo(rec: Partial<OffshoreLimit>, errors: string[]): void {
  const value = rec.limitNo;
  if (value === undefined || value.trim() === '') {
    errors.push('limit no is required');
  } else if (value.length > 12) {
    errors.push('limit no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<OffshoreLimit>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<OffshoreLimit>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<OffshoreLimit>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkApprovedFlag(rec: Partial<OffshoreLimit>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkReserveAmount(rec: Partial<OffshoreLimit>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<OffshoreLimit>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<OffshoreLimit>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPerilCode(rec: Partial<OffshoreLimit>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkSettlementDate(rec: Partial<OffshoreLimit>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateOffshoreLimit(rec: Partial<OffshoreLimit>): string[] {
  const errors: string[] = [];
  checkLimitNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCountryCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkContactEmail(rec, errors);
  checkPerilCode(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

