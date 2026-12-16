// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-surveyor - ahead of the audit cut-off

import { ApacOffshoreSurveyor } from './apac-offshore-surveyor.model';

function checkSurveyorNo(rec: Partial<ApacOffshoreSurveyor>, errors: string[]): void {
  const value = rec.surveyorNo;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor no is required');
  } else if (value.length > 12) {
    errors.push('surveyor no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<ApacOffshoreSurveyor>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkPriority(rec: Partial<ApacOffshoreSurveyor>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacOffshoreSurveyor>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRemarks(rec: Partial<ApacOffshoreSurveyor>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkVesselName(rec: Partial<ApacOffshoreSurveyor>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkQuantity(rec: Partial<ApacOffshoreSurveyor>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<ApacOffshoreSurveyor>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ApacOffshoreSurveyor>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacOffshoreSurveyor>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacOffshoreSurveyor>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkTreatyRef(rec: Partial<ApacOffshoreSurveyor>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkPerilCode(rec: Partial<ApacOffshoreSurveyor>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

export function validateApacOffshoreSurveyor(rec: Partial<ApacOffshoreSurveyor>): string[] {
  const errors: string[] = [];
  checkSurveyorNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkPriority(rec, errors);
  checkLienFlag(rec, errors);
  checkRemarks(rec, errors);
  checkVesselName(rec, errors);
  checkQuantity(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkContactEmail(rec, errors);
  checkCreatedTs(rec, errors);
  checkTreatyRef(rec, errors);
  checkPerilCode(rec, errors);
  return errors;
}

