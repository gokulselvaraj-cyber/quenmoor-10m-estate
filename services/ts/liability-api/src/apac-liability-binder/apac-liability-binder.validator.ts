// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-binder - when the vessel changes flag

import { ApacLiabilityBinder } from './apac-liability-binder.model';

function checkBinderNo(rec: Partial<ApacLiabilityBinder>, errors: string[]): void {
  const value = rec.binderNo;
  if (value === undefined || value.trim() === '') {
    errors.push('binder no is required');
  } else if (value.length > 12) {
    errors.push('binder no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityBinder>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<ApacLiabilityBinder>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacLiabilityBinder>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<ApacLiabilityBinder>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkRemarks(rec: Partial<ApacLiabilityBinder>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacLiabilityBinder>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacLiabilityBinder>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<ApacLiabilityBinder>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacLiabilityBinder>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacLiabilityBinder>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<ApacLiabilityBinder>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacLiabilityBinder>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

export function validateApacLiabilityBinder(rec: Partial<ApacLiabilityBinder>): string[] {
  const errors: string[] = [];
  checkBinderNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkCountryCode(rec, errors);
  checkExpiryDate(rec, errors);
  checkRatePct(rec, errors);
  checkRemarks(rec, errors);
  checkReserveAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkContactEmail(rec, errors);
  checkVoyageRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkPriority(rec, errors);
  checkPortOfDischarge(rec, errors);
  return errors;
}

