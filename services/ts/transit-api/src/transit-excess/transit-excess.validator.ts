// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-excess - for the nightly close

import { TransitExcess } from './transit-excess.model';

function checkExcessNo(rec: Partial<TransitExcess>, errors: string[]): void {
  const value = rec.excessNo;
  if (value === undefined || value.trim() === '') {
    errors.push('excess no is required');
  } else if (value.length > 12) {
    errors.push('excess no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<TransitExcess>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkInsuredName(rec: Partial<TransitExcess>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkApprovedFlag(rec: Partial<TransitExcess>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkDeductibleAmount(rec: Partial<TransitExcess>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCountryCode(rec: Partial<TransitExcess>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkSurveyorRef(rec: Partial<TransitExcess>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<TransitExcess>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRatePct(rec: Partial<TransitExcess>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkEffectiveDate(rec: Partial<TransitExcess>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkUpdatedTs(rec: Partial<TransitExcess>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateTransitExcess(rec: Partial<TransitExcess>): string[] {
  const errors: string[] = [];
  checkExcessNo(rec, errors);
  checkTransitRef(rec, errors);
  checkInsuredName(rec, errors);
  checkApprovedFlag(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkSurveyorRef(rec, errors);
  checkLienFlag(rec, errors);
  checkRatePct(rec, errors);
  checkEffectiveDate(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

