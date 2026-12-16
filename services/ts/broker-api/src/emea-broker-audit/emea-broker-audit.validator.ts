// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-audit - when the surveyor report arrives

import { EmeaBrokerAudit } from './emea-broker-audit.model';

function checkAuditNo(rec: Partial<EmeaBrokerAudit>, errors: string[]): void {
  const value = rec.auditNo;
  if (value === undefined || value.trim() === '') {
    errors.push('audit no is required');
  } else if (value.length > 12) {
    errors.push('audit no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerAudit>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 12) {
    errors.push('broker ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaBrokerAudit>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkContainerCount(rec: Partial<EmeaBrokerAudit>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaBrokerAudit>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaBrokerAudit>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaBrokerAudit>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkGrossAmount(rec: Partial<EmeaBrokerAudit>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaBrokerAudit>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPriority(rec: Partial<EmeaBrokerAudit>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaBrokerAudit>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaBrokerAudit>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkLineCount(rec: Partial<EmeaBrokerAudit>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

export function validateEmeaBrokerAudit(rec: Partial<EmeaBrokerAudit>): string[] {
  const errors: string[] = [];
  checkAuditNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkLienFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkStatusCode(rec, errors);
  checkSumInsured(rec, errors);
  checkExpiryDate(rec, errors);
  checkGrossAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPriority(rec, errors);
  checkCreatedTs(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkLineCount(rec, errors);
  return errors;
}

