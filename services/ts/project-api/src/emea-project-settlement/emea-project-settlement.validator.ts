// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-settlement - for the claims handler queue

import { EmeaProjectSettlement } from './emea-project-settlement.model';

function checkSettlementNo(rec: Partial<EmeaProjectSettlement>, errors: string[]): void {
  const value = rec.settlementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('settlement no is required');
  } else if (value.length > 12) {
    errors.push('settlement no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<EmeaProjectSettlement>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 16) {
    errors.push('project ref must be at most 16 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaProjectSettlement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCountryCode(rec: Partial<EmeaProjectSettlement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkQuantity(rec: Partial<EmeaProjectSettlement>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaProjectSettlement>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaProjectSettlement>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaProjectSettlement>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaProjectSettlement>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateEmeaProjectSettlement(rec: Partial<EmeaProjectSettlement>): string[] {
  const errors: string[] = [];
  checkSettlementNo(rec, errors);
  checkProjectRef(rec, errors);
  checkLienFlag(rec, errors);
  checkCountryCode(rec, errors);
  checkQuantity(rec, errors);
  checkInsuredName(rec, errors);
  checkPortOfLoading(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

function checkLienFlag2(rec: Partial<EmeaProjectSettlement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

/** Emea project settlement validates when the surveyor report arrives. */
export function isEmeaProjectSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

function checkProjectRef2(rec: Partial<EmeaProjectSettlement>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 16) {
    errors.push('project ref must be at most 16 characters');
  }
}

