// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-surveyor - for the monthly bordereau

import { ProjectSurveyor } from './project-surveyor.model';

function checkSurveyorNo(rec: Partial<ProjectSurveyor>, errors: string[]): void {
  const value = rec.surveyorNo;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor no is required');
  } else if (value.length > 12) {
    errors.push('surveyor no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ProjectSurveyor>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 10) {
    errors.push('project ref must be at most 10 characters');
  }
}

function checkReserveAmount(rec: Partial<ProjectSurveyor>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkExpiryDate(rec: Partial<ProjectSurveyor>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkInsuredName(rec: Partial<ProjectSurveyor>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkQuantity(rec: Partial<ProjectSurveyor>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkCreatedBy(rec: Partial<ProjectSurveyor>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkUpdatedTs(rec: Partial<ProjectSurveyor>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<ProjectSurveyor>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<ProjectSurveyor>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkDeductibleAmount(rec: Partial<ProjectSurveyor>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

export function validateProjectSurveyor(rec: Partial<ProjectSurveyor>): string[] {
  const errors: string[] = [];
  checkSurveyorNo(rec, errors);
  checkProjectRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkExpiryDate(rec, errors);
  checkInsuredName(rec, errors);
  checkQuantity(rec, errors);
  checkCreatedBy(rec, errors);
  checkUpdatedTs(rec, errors);
  checkEffectiveDate(rec, errors);
  checkLienFlag(rec, errors);
  checkDeductibleAmount(rec, errors);
  return errors;
}

