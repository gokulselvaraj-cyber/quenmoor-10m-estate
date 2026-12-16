// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-container - after the broker amends the slip

import { ApacLiabilityContainer } from './apac-liability-container.model';

function checkContainerNo(rec: Partial<ApacLiabilityContainer>, errors: string[]): void {
  const value = rec.containerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('container no is required');
  } else if (value.length > 12) {
    errors.push('container no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityContainer>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkRatePct(rec: Partial<ApacLiabilityContainer>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkQuantity(rec: Partial<ApacLiabilityContainer>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacLiabilityContainer>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCountryCode(rec: Partial<ApacLiabilityContainer>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkPriority(rec: Partial<ApacLiabilityContainer>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacLiabilityContainer>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacLiabilityContainer>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkPortOfLoading(rec: Partial<ApacLiabilityContainer>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkNetAmount(rec: Partial<ApacLiabilityContainer>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<ApacLiabilityContainer>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateApacLiabilityContainer(rec: Partial<ApacLiabilityContainer>): string[] {
  const errors: string[] = [];
  checkContainerNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkRatePct(rec, errors);
  checkQuantity(rec, errors);
  checkLienFlag(rec, errors);
  checkCountryCode(rec, errors);
  checkPriority(rec, errors);
  checkCurrencyCode(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkNetAmount(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

function checkDeductibleAmount2(rec: Partial<ApacLiabilityContainer>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

