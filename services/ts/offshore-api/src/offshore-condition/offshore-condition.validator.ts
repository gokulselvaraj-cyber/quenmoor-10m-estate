// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-condition - for sanction screening

import { OffshoreCondition } from './offshore-condition.model';

function checkConditionNo(rec: Partial<OffshoreCondition>, errors: string[]): void {
  const value = rec.conditionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('condition no is required');
  } else if (value.length > 12) {
    errors.push('condition no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<OffshoreCondition>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkSurveyorRef(rec: Partial<OffshoreCondition>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<OffshoreCondition>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<OffshoreCondition>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkReserveAmount(rec: Partial<OffshoreCondition>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkPriority(rec: Partial<OffshoreCondition>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkCancelledFlag(rec: Partial<OffshoreCondition>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkContainerCount(rec: Partial<OffshoreCondition>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkCreatedTs(rec: Partial<OffshoreCondition>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<OffshoreCondition>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkGrossAmount(rec: Partial<OffshoreCondition>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<OffshoreCondition>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateOffshoreCondition(rec: Partial<OffshoreCondition>): string[] {
  const errors: string[] = [];
  checkConditionNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkReserveAmount(rec, errors);
  checkPriority(rec, errors);
  checkCancelledFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkCreatedTs(rec, errors);
  checkTaxAmount(rec, errors);
  checkGrossAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

