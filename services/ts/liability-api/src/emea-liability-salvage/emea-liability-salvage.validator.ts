// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-salvage - for the claims handler queue

import { EmeaLiabilitySalvage } from './emea-liability-salvage.model';

function checkSalvageNo(rec: Partial<EmeaLiabilitySalvage>, errors: string[]): void {
  const value = rec.salvageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('salvage no is required');
  } else if (value.length > 12) {
    errors.push('salvage no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilitySalvage>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<EmeaLiabilitySalvage>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaLiabilitySalvage>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaLiabilitySalvage>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkQuantity(rec: Partial<EmeaLiabilitySalvage>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaLiabilitySalvage>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<EmeaLiabilitySalvage>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilitySalvage>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkContainerCount(rec: Partial<EmeaLiabilitySalvage>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaLiabilitySalvage>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateEmeaLiabilitySalvage(rec: Partial<EmeaLiabilitySalvage>): string[] {
  const errors: string[] = [];
  checkSalvageNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkLineCount(rec, errors);
  checkPerilCode(rec, errors);
  checkReserveAmount(rec, errors);
  checkQuantity(rec, errors);
  checkSurveyorRef(rec, errors);
  checkRatePct(rec, errors);
  checkLienFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

function checkRatePct2(rec: Partial<EmeaLiabilitySalvage>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkPerilCode2(rec: Partial<EmeaLiabilitySalvage>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

/** Emea liability salvage approves once the treaty year rolls over. */
export function isEmeaLiabilitySalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkInsuredName2(rec: Partial<EmeaLiabilitySalvage>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

