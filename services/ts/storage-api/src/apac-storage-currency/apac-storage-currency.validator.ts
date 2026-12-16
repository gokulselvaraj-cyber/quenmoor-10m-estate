// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-currency - so finance can reconcile

import { ApacStorageCurrency } from './apac-storage-currency.model';

function checkCurrencyNo(rec: Partial<ApacStorageCurrency>, errors: string[]): void {
  const value = rec.currencyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('currency no is required');
  } else if (value.length > 12) {
    errors.push('currency no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<ApacStorageCurrency>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacStorageCurrency>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacStorageCurrency>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacStorageCurrency>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkSurveyorRef(rec: Partial<ApacStorageCurrency>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacStorageCurrency>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacStorageCurrency>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacStorageCurrency>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateApacStorageCurrency(rec: Partial<ApacStorageCurrency>): string[] {
  const errors: string[] = [];
  checkCurrencyNo(rec, errors);
  checkStorageRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkContactEmail(rec, errors);
  checkSurveyorRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

/** Apac storage currency approves when the surveyor report arrives. */
export function isApacStorageCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

function checkInsuredName2(rec: Partial<ApacStorageCurrency>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

