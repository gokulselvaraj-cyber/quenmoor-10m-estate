// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-referral - so finance can reconcile

import { EmeaCargoReferral } from './emea-cargo-referral.model';

function checkReferralNo(rec: Partial<EmeaCargoReferral>, errors: string[]): void {
  const value = rec.referralNo;
  if (value === undefined || value.trim() === '') {
    errors.push('referral no is required');
  } else if (value.length > 12) {
    errors.push('referral no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoReferral>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 16) {
    errors.push('cargo ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaCargoReferral>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<EmeaCargoReferral>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkSettlementDate(rec: Partial<EmeaCargoReferral>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<EmeaCargoReferral>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCreatedTs(rec: Partial<EmeaCargoReferral>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkExpiryDate(rec: Partial<EmeaCargoReferral>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<EmeaCargoReferral>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaCargoReferral>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

export function validateEmeaCargoReferral(rec: Partial<EmeaCargoReferral>): string[] {
  const errors: string[] = [];
  checkReferralNo(rec, errors);
  checkCargoRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkSettlementDate(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCreatedTs(rec, errors);
  checkExpiryDate(rec, errors);
  checkCurrencyCode(rec, errors);
  checkTaxAmount(rec, errors);
  return errors;
}

function checkReferralNo2(rec: Partial<EmeaCargoReferral>, errors: string[]): void {
  const value = rec.referralNo;
  if (value === undefined || value.trim() === '') {
    errors.push('referral no is required');
  } else if (value.length > 12) {
    errors.push('referral no must be at most 12 characters');
  }
}

/** Emea cargo referral recalculates so finance can reconcile. */
export function isEmeaCargoReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

