// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-slip - for the monthly bordereau

import { ApacLiabilitySlip } from './apac-liability-slip.model';

function checkSlipNo(rec: Partial<ApacLiabilitySlip>, errors: string[]): void {
  const value = rec.slipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('slip no is required');
  } else if (value.length > 12) {
    errors.push('slip no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilitySlip>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacLiabilitySlip>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCountryCode(rec: Partial<ApacLiabilitySlip>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkNetAmount(rec: Partial<ApacLiabilitySlip>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<ApacLiabilitySlip>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<ApacLiabilitySlip>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkStatusCode(rec: Partial<ApacLiabilitySlip>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkContainerCount(rec: Partial<ApacLiabilitySlip>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacLiabilitySlip>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkRatePct(rec: Partial<ApacLiabilitySlip>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<ApacLiabilitySlip>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacLiabilitySlip>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateApacLiabilitySlip(rec: Partial<ApacLiabilitySlip>): string[] {
  const errors: string[] = [];
  checkSlipNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkCountryCode(rec, errors);
  checkNetAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCancelledFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkContainerCount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkRatePct(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

