// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-excess - for the nightly close

import { EmeaReinsuranceExcess } from './emea-reinsurance-excess.model';

function checkExcessNo(rec: Partial<EmeaReinsuranceExcess>, errors: string[]): void {
  const value = rec.excessNo;
  if (value === undefined || value.trim() === '') {
    errors.push('excess no is required');
  } else if (value.length > 12) {
    errors.push('excess no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceExcess>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaReinsuranceExcess>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<EmeaReinsuranceExcess>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkLineCount(rec: Partial<EmeaReinsuranceExcess>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaReinsuranceExcess>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaReinsuranceExcess>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkGrossAmount(rec: Partial<EmeaReinsuranceExcess>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaReinsuranceExcess>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkVesselName(rec: Partial<EmeaReinsuranceExcess>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkPriority(rec: Partial<EmeaReinsuranceExcess>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkCountryCode(rec: Partial<EmeaReinsuranceExcess>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaReinsuranceExcess>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkCargoClass(rec: Partial<EmeaReinsuranceExcess>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateEmeaReinsuranceExcess(rec: Partial<EmeaReinsuranceExcess>): string[] {
  const errors: string[] = [];
  checkExcessNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkLineCount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkNetAmount(rec, errors);
  checkGrossAmount(rec, errors);
  checkInsuredName(rec, errors);
  checkVesselName(rec, errors);
  checkPriority(rec, errors);
  checkCountryCode(rec, errors);
  checkContainerCount(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

