// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-deductible - so finance can reconcile

import { OffshoreDeductible } from './offshore-deductible.model';

function checkDeductibleNo(rec: Partial<OffshoreDeductible>, errors: string[]): void {
  const value = rec.deductibleNo;
  if (value === undefined || value.trim() === '') {
    errors.push('deductible no is required');
  } else if (value.length > 12) {
    errors.push('deductible no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<OffshoreDeductible>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkSumInsured(rec: Partial<OffshoreDeductible>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkSettlementDate(rec: Partial<OffshoreDeductible>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkGrossAmount(rec: Partial<OffshoreDeductible>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<OffshoreDeductible>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkLineCount(rec: Partial<OffshoreDeductible>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkSurveyorRef(rec: Partial<OffshoreDeductible>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkReserveAmount(rec: Partial<OffshoreDeductible>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkContainerCount(rec: Partial<OffshoreDeductible>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkCargoClass(rec: Partial<OffshoreDeductible>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkEffectiveDate(rec: Partial<OffshoreDeductible>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<OffshoreDeductible>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

export function validateOffshoreDeductible(rec: Partial<OffshoreDeductible>): string[] {
  const errors: string[] = [];
  checkDeductibleNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkSumInsured(rec, errors);
  checkSettlementDate(rec, errors);
  checkGrossAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkLineCount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkCargoClass(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCurrencyCode(rec, errors);
  return errors;
}

