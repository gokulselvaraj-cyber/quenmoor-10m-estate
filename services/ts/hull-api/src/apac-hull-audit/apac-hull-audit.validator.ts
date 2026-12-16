// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-audit - ahead of the audit cut-off

import { ApacHullAudit } from './apac-hull-audit.model';

function checkAuditNo(rec: Partial<ApacHullAudit>, errors: string[]): void {
  const value = rec.auditNo;
  if (value === undefined || value.trim() === '') {
    errors.push('audit no is required');
  } else if (value.length > 12) {
    errors.push('audit no must be at most 12 characters');
  }
}

function checkHullRef(rec: Partial<ApacHullAudit>, errors: string[]): void {
  const value = rec.hullRef;
  if (value === undefined || value.trim() === '') {
    errors.push('hull ref is required');
  } else if (value.length > 10) {
    errors.push('hull ref must be at most 10 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacHullAudit>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacHullAudit>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkTaxAmount(rec: Partial<ApacHullAudit>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkNetAmount(rec: Partial<ApacHullAudit>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacHullAudit>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCargoClass(rec: Partial<ApacHullAudit>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkPriority(rec: Partial<ApacHullAudit>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkPortOfLoading(rec: Partial<ApacHullAudit>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacHullAudit>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateApacHullAudit(rec: Partial<ApacHullAudit>): string[] {
  const errors: string[] = [];
  checkAuditNo(rec, errors);
  checkHullRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCurrencyCode(rec, errors);
  checkTaxAmount(rec, errors);
  checkNetAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkCargoClass(rec, errors);
  checkPriority(rec, errors);
  checkPortOfLoading(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

