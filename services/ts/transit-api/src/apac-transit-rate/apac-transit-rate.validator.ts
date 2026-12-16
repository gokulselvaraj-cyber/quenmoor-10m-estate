// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-rate - after the broker amends the slip

import { ApacTransitRate } from './apac-transit-rate.model';

function checkRateNo(rec: Partial<ApacTransitRate>, errors: string[]): void {
  const value = rec.rateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('rate no is required');
  } else if (value.length > 12) {
    errors.push('rate no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<ApacTransitRate>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 12) {
    errors.push('transit ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacTransitRate>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<ApacTransitRate>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacTransitRate>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCountryCode(rec: Partial<ApacTransitRate>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkPerilCode(rec: Partial<ApacTransitRate>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkSumInsured(rec: Partial<ApacTransitRate>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacTransitRate>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCreatedBy(rec: Partial<ApacTransitRate>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateApacTransitRate(rec: Partial<ApacTransitRate>): string[] {
  const errors: string[] = [];
  checkRateNo(rec, errors);
  checkTransitRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkContactEmail(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCountryCode(rec, errors);
  checkPerilCode(rec, errors);
  checkSumInsured(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

