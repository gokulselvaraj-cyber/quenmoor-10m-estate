// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-condition - for the monthly bordereau

import { EmeaOffshoreCondition } from './emea-offshore-condition.model';

function checkConditionNo(rec: Partial<EmeaOffshoreCondition>, errors: string[]): void {
  const value = rec.conditionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('condition no is required');
  } else if (value.length > 12) {
    errors.push('condition no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreCondition>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaOffshoreCondition>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<EmeaOffshoreCondition>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaOffshoreCondition>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkTaxAmount(rec: Partial<EmeaOffshoreCondition>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaOffshoreCondition>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaOffshoreCondition>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaOffshoreCondition>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaOffshoreCondition>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

export function validateEmeaOffshoreCondition(rec: Partial<EmeaOffshoreCondition>): string[] {
  const errors: string[] = [];
  checkConditionNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkContactEmail(rec, errors);
  checkLienFlag(rec, errors);
  checkTaxAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkPerilCode(rec, errors);
  return errors;
}

