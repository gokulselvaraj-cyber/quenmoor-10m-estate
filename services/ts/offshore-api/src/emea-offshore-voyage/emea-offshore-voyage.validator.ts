// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-voyage - when the surveyor report arrives

import { EmeaOffshoreVoyage } from './emea-offshore-voyage.model';

function checkVoyageNo(rec: Partial<EmeaOffshoreVoyage>, errors: string[]): void {
  const value = rec.voyageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage no is required');
  } else if (value.length > 12) {
    errors.push('voyage no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreVoyage>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaOffshoreVoyage>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkSumInsured(rec: Partial<EmeaOffshoreVoyage>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaOffshoreVoyage>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaOffshoreVoyage>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaOffshoreVoyage>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkContactEmail(rec: Partial<EmeaOffshoreVoyage>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaOffshoreVoyage>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkPriority(rec: Partial<EmeaOffshoreVoyage>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

export function validateEmeaOffshoreVoyage(rec: Partial<EmeaOffshoreVoyage>): string[] {
  const errors: string[] = [];
  checkVoyageNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkSumInsured(rec, errors);
  checkPerilCode(rec, errors);
  checkSurveyorRef(rec, errors);
  checkContainerCount(rec, errors);
  checkContactEmail(rec, errors);
  checkExpiryDate(rec, errors);
  checkPriority(rec, errors);
  return errors;
}

