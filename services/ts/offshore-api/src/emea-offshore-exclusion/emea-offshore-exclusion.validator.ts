// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-exclusion - for the claims handler queue

import { EmeaOffshoreExclusion } from './emea-offshore-exclusion.model';

function checkExclusionNo(rec: Partial<EmeaOffshoreExclusion>, errors: string[]): void {
  const value = rec.exclusionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exclusion no is required');
  } else if (value.length > 12) {
    errors.push('exclusion no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreExclusion>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaOffshoreExclusion>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaOffshoreExclusion>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaOffshoreExclusion>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkPriority(rec: Partial<EmeaOffshoreExclusion>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaOffshoreExclusion>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkRatePct(rec: Partial<EmeaOffshoreExclusion>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCountryCode(rec: Partial<EmeaOffshoreExclusion>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaOffshoreExclusion>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateEmeaOffshoreExclusion(rec: Partial<EmeaOffshoreExclusion>): string[] {
  const errors: string[] = [];
  checkExclusionNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkPerilCode(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkPriority(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkRatePct(rec, errors);
  checkCountryCode(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

function checkVoyageRef2(rec: Partial<EmeaOffshoreExclusion>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkOffshoreRef2(rec: Partial<EmeaOffshoreExclusion>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkVoyageRef3(rec: Partial<EmeaOffshoreExclusion>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkExclusionNo2(rec: Partial<EmeaOffshoreExclusion>, errors: string[]): void {
  const value = rec.exclusionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exclusion no is required');
  } else if (value.length > 12) {
    errors.push('exclusion no must be at most 12 characters');
  }
}

