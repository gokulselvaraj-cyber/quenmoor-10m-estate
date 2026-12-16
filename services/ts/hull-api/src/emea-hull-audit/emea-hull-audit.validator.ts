// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-audit - before it reaches the ledger

import { EmeaHullAudit } from './emea-hull-audit.model';

function checkAuditNo(rec: Partial<EmeaHullAudit>, errors: string[]): void {
  const value = rec.auditNo;
  if (value === undefined || value.trim() === '') {
    errors.push('audit no is required');
  } else if (value.length > 12) {
    errors.push('audit no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<EmeaHullAudit>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 16) {
    errors.push('hull ref must be at most 16 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaHullAudit>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkApprovedFlag(rec: Partial<EmeaHullAudit>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCreatedBy(rec: Partial<EmeaHullAudit>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaHullAudit>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaHullAudit>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkLineCount(rec: Partial<EmeaHullAudit>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkGrossAmount(rec: Partial<EmeaHullAudit>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaHullAudit>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateEmeaHullAudit(rec: Partial<EmeaHullAudit>): string[] {
  const errors: string[] = [];
  checkAuditNo(rec, errors);
  checkHullRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkNetAmount(rec, errors);
  checkVoyageRef(rec, errors);
  checkLineCount(rec, errors);
  checkGrossAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

