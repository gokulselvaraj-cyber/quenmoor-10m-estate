// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-hold - so finance can reconcile

import { ProjectHold } from './project-hold.model';

function checkHoldNo(rec: Partial<ProjectHold>, errors: string[]): void {
  const value = rec.holdNo;
  if (value === undefined || value.trim() === '') {
    errors.push('hold no is required');
  } else if (value.length > 12) {
    errors.push('hold no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ProjectHold>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 10) {
    errors.push('project ref must be at most 10 characters');
  }
}

function checkSettlementDate(rec: Partial<ProjectHold>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkPriority(rec: Partial<ProjectHold>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkLineCount(rec: Partial<ProjectHold>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ProjectHold>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkInsuredName(rec: Partial<ProjectHold>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ProjectHold>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkRatePct(rec: Partial<ProjectHold>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkVesselName(rec: Partial<ProjectHold>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

export function validateProjectHold(rec: Partial<ProjectHold>): string[] {
  const errors: string[] = [];
  checkHoldNo(rec, errors);
  checkProjectRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkPriority(rec, errors);
  checkLineCount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkInsuredName(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkRatePct(rec, errors);
  checkVesselName(rec, errors);
  return errors;
}

