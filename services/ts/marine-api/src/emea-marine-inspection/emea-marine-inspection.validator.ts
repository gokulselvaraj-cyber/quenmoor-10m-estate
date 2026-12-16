// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-inspection - ahead of the audit cut-off

import { EmeaMarineInspection } from './emea-marine-inspection.model';

function checkInspectionNo(rec: Partial<EmeaMarineInspection>, errors: string[]): void {
  const value = rec.inspectionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('inspection no is required');
  } else if (value.length > 12) {
    errors.push('inspection no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineInspection>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaMarineInspection>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkContactEmail(rec: Partial<EmeaMarineInspection>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkRatePct(rec: Partial<EmeaMarineInspection>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaMarineInspection>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkDeductibleAmount(rec: Partial<EmeaMarineInspection>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaMarineInspection>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkVesselName(rec: Partial<EmeaMarineInspection>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaMarineInspection>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateEmeaMarineInspection(rec: Partial<EmeaMarineInspection>): string[] {
  const errors: string[] = [];
  checkInspectionNo(rec, errors);
  checkMarineRef(rec, errors);
  checkContainerCount(rec, errors);
  checkContactEmail(rec, errors);
  checkRatePct(rec, errors);
  checkApprovedFlag(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkVesselName(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

