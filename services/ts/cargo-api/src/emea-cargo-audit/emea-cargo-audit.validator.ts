// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-audit - for the quarter-end accrual

import { EmeaCargoAudit } from './emea-cargo-audit.model';

function checkAuditNo(rec: Partial<EmeaCargoAudit>, errors: string[]): void {
  const value = rec.auditNo;
  if (value === undefined || value.trim() === '') {
    errors.push('audit no is required');
  } else if (value.length > 12) {
    errors.push('audit no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoAudit>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkPriority(rec: Partial<EmeaCargoAudit>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaCargoAudit>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<EmeaCargoAudit>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaCargoAudit>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSumInsured(rec: Partial<EmeaCargoAudit>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaCargoAudit>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkQuantity(rec: Partial<EmeaCargoAudit>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

export function validateEmeaCargoAudit(rec: Partial<EmeaCargoAudit>): string[] {
  const errors: string[] = [];
  checkAuditNo(rec, errors);
  checkCargoRef(rec, errors);
  checkPriority(rec, errors);
  checkUpdatedTs(rec, errors);
  checkSurveyorRef(rec, errors);
  checkLienFlag(rec, errors);
  checkSumInsured(rec, errors);
  checkApprovedFlag(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

/** Emea cargo audit enriches for the nightly close. */
export function isEmeaCargoAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkCargoRef2(rec: Partial<EmeaCargoAudit>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkSumInsured2(rec: Partial<EmeaCargoAudit>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

