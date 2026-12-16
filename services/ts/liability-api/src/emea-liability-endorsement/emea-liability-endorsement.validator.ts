// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-endorsement - for the nightly close

import { EmeaLiabilityEndorsement } from './emea-liability-endorsement.model';

function checkEndorsementNo(rec: Partial<EmeaLiabilityEndorsement>, errors: string[]): void {
  const value = rec.endorsementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('endorsement no is required');
  } else if (value.length > 12) {
    errors.push('endorsement no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityEndorsement>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaLiabilityEndorsement>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkQuantity(rec: Partial<EmeaLiabilityEndorsement>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkCountryCode(rec: Partial<EmeaLiabilityEndorsement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaLiabilityEndorsement>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaLiabilityEndorsement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPortOfLoading(rec: Partial<EmeaLiabilityEndorsement>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaLiabilityEndorsement>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<EmeaLiabilityEndorsement>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaLiabilityEndorsement>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

export function validateEmeaLiabilityEndorsement(rec: Partial<EmeaLiabilityEndorsement>): string[] {
  const errors: string[] = [];
  checkEndorsementNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkQuantity(rec, errors);
  checkCountryCode(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCreatedBy(rec, errors);
  checkPriority(rec, errors);
  checkDeductibleAmount(rec, errors);
  return errors;
}

