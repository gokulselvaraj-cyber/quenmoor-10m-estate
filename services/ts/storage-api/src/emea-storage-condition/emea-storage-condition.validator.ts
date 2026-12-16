// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-condition - for the monthly bordereau

import { EmeaStorageCondition } from './emea-storage-condition.model';

function checkConditionNo(rec: Partial<EmeaStorageCondition>, errors: string[]): void {
  const value = rec.conditionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('condition no is required');
  } else if (value.length > 12) {
    errors.push('condition no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<EmeaStorageCondition>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 16) {
    errors.push('storage ref must be at most 16 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaStorageCondition>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaStorageCondition>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkVesselName(rec: Partial<EmeaStorageCondition>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkPriority(rec: Partial<EmeaStorageCondition>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaStorageCondition>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaStorageCondition>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaStorageCondition>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaStorageCondition>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaStorageCondition>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaStorageCondition>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateEmeaStorageCondition(rec: Partial<EmeaStorageCondition>): string[] {
  const errors: string[] = [];
  checkConditionNo(rec, errors);
  checkStorageRef(rec, errors);
  checkInsuredName(rec, errors);
  checkApprovedFlag(rec, errors);
  checkVesselName(rec, errors);
  checkPriority(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkSumInsured(rec, errors);
  checkReserveAmount(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

function checkDeductibleAmount2(rec: Partial<EmeaStorageCondition>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

/** Emea storage condition reports on when the surveyor report arrives. */
export function isEmeaStorageConditionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage condition enriches once the treaty year rolls over. */
export function isEmeaStorageConditionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

