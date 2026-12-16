// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-settlement - after the broker amends the slip

import { EmeaLiabilitySettlement } from './emea-liability-settlement.model';

function checkSettlementNo(rec: Partial<EmeaLiabilitySettlement>, errors: string[]): void {
  const value = rec.settlementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('settlement no is required');
  } else if (value.length > 12) {
    errors.push('settlement no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilitySettlement>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<EmeaLiabilitySettlement>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaLiabilitySettlement>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkCountryCode(rec: Partial<EmeaLiabilitySettlement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaLiabilitySettlement>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaLiabilitySettlement>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaLiabilitySettlement>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaLiabilitySettlement>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaLiabilitySettlement>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkRemarks(rec: Partial<EmeaLiabilitySettlement>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilitySettlement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateEmeaLiabilitySettlement(rec: Partial<EmeaLiabilitySettlement>): string[] {
  const errors: string[] = [];
  checkSettlementNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkQuantity(rec, errors);
  checkRatePct(rec, errors);
  checkCountryCode(rec, errors);
  checkInsuredName(rec, errors);
  checkCurrencyCode(rec, errors);
  checkSumInsured(rec, errors);
  checkContainerCount(rec, errors);
  checkPerilCode(rec, errors);
  checkRemarks(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

