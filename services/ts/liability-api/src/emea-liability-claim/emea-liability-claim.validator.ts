// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-claim - for sanction screening

import { EmeaLiabilityClaim } from './emea-liability-claim.model';

function checkClaimNo(rec: Partial<EmeaLiabilityClaim>, errors: string[]): void {
  const value = rec.claimNo;
  if (value === undefined || value.trim() === '') {
    errors.push('claim no is required');
  } else if (value.length > 12) {
    errors.push('claim no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityClaim>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaLiabilityClaim>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaLiabilityClaim>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaLiabilityClaim>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaLiabilityClaim>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaLiabilityClaim>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkQuantity(rec: Partial<EmeaLiabilityClaim>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaLiabilityClaim>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaLiabilityClaim>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaLiabilityClaim(rec: Partial<EmeaLiabilityClaim>): string[] {
  const errors: string[] = [];
  checkClaimNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkCreatedBy(rec, errors);
  checkBrokerRef(rec, errors);
  checkCurrencyCode(rec, errors);
  checkQuantity(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

