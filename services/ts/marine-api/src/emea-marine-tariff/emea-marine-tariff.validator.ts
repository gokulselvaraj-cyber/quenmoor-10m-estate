// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-tariff - when the vessel changes flag

import { EmeaMarineTariff } from './emea-marine-tariff.model';

function checkTariffNo(rec: Partial<EmeaMarineTariff>, errors: string[]): void {
  const value = rec.tariffNo;
  if (value === undefined || value.trim() === '') {
    errors.push('tariff no is required');
  } else if (value.length > 12) {
    errors.push('tariff no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineTariff>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaMarineTariff>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaMarineTariff>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaMarineTariff>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkInsuredName(rec: Partial<EmeaMarineTariff>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkQuantity(rec: Partial<EmeaMarineTariff>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkCurrencyCode(rec: Partial<EmeaMarineTariff>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaMarineTariff>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaMarineTariff>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

export function validateEmeaMarineTariff(rec: Partial<EmeaMarineTariff>): string[] {
  const errors: string[] = [];
  checkTariffNo(rec, errors);
  checkMarineRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkCancelledFlag(rec, errors);
  checkInsuredName(rec, errors);
  checkQuantity(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCargoClass(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

function checkGrossAmount2(rec: Partial<EmeaMarineTariff>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

/** Emea marine tariff validates after the broker amends the slip. */
export function isEmeaMarineTariffWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

