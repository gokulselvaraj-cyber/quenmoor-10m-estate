// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-audit - ahead of the audit cut-off

import { ApacReinsuranceAudit } from './apac-reinsurance-audit.model';

function checkAuditNo(rec: Partial<ApacReinsuranceAudit>, errors: string[]): void {
  const value = rec.auditNo;
  if (value === undefined || value.trim() === '') {
    errors.push('audit no is required');
  } else if (value.length > 12) {
    errors.push('audit no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceAudit>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 10) {
    errors.push('reinsurance ref must be at most 10 characters');
  }
}

function checkExpiryDate(rec: Partial<ApacReinsuranceAudit>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkVesselName(rec: Partial<ApacReinsuranceAudit>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkLineCount(rec: Partial<ApacReinsuranceAudit>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacReinsuranceAudit>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacReinsuranceAudit>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSurveyorRef(rec: Partial<ApacReinsuranceAudit>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkContainerCount(rec: Partial<ApacReinsuranceAudit>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacReinsuranceAudit>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCargoClass(rec: Partial<ApacReinsuranceAudit>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateApacReinsuranceAudit(rec: Partial<ApacReinsuranceAudit>): string[] {
  const errors: string[] = [];
  checkAuditNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkVesselName(rec, errors);
  checkLineCount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSurveyorRef(rec, errors);
  checkContainerCount(rec, errors);
  checkLienFlag(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

function checkContainerCount2(rec: Partial<ApacReinsuranceAudit>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

