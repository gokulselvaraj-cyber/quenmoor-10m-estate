// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-voyage - for sanction screening

import { ApacLiabilityVoyage } from './apac-liability-voyage.model';

function checkVoyageNo(rec: Partial<ApacLiabilityVoyage>, errors: string[]): void {
  const value = rec.voyageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage no is required');
  } else if (value.length > 12) {
    errors.push('voyage no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityVoyage>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacLiabilityVoyage>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkRatePct(rec: Partial<ApacLiabilityVoyage>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkTreatyRef(rec: Partial<ApacLiabilityVoyage>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkUpdatedTs(rec: Partial<ApacLiabilityVoyage>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPriority(rec: Partial<ApacLiabilityVoyage>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ApacLiabilityVoyage>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<ApacLiabilityVoyage>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacLiabilityVoyage>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacLiabilityVoyage>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

export function validateApacLiabilityVoyage(rec: Partial<ApacLiabilityVoyage>): string[] {
  const errors: string[] = [];
  checkVoyageNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkRatePct(rec, errors);
  checkTreatyRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPriority(rec, errors);
  checkSurveyorRef(rec, errors);
  checkQuantity(rec, errors);
  checkInsuredName(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

