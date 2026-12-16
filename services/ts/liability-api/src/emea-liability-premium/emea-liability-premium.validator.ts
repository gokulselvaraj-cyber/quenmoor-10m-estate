// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-premium - when the vessel changes flag

import { EmeaLiabilityPremium } from './emea-liability-premium.model';

function checkPremiumNo(rec: Partial<EmeaLiabilityPremium>, errors: string[]): void {
  const value = rec.premiumNo;
  if (value === undefined || value.trim() === '') {
    errors.push('premium no is required');
  } else if (value.length > 12) {
    errors.push('premium no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityPremium>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkRatePct(rec: Partial<EmeaLiabilityPremium>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaLiabilityPremium>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaLiabilityPremium>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<EmeaLiabilityPremium>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<EmeaLiabilityPremium>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaLiabilityPremium>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaLiabilityPremium>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaLiabilityPremium>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateEmeaLiabilityPremium(rec: Partial<EmeaLiabilityPremium>): string[] {
  const errors: string[] = [];
  checkPremiumNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkRatePct(rec, errors);
  checkCreatedBy(rec, errors);
  checkEffectiveDate(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCurrencyCode(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

