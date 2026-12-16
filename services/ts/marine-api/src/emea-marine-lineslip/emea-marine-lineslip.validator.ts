// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-lineslip - for the quarter-end accrual

import { EmeaMarineLineslip } from './emea-marine-lineslip.model';

function checkLineslipNo(rec: Partial<EmeaMarineLineslip>, errors: string[]): void {
  const value = rec.lineslipNo;
  if (value === undefined || value.trim() === '') {
    errors.push('lineslip no is required');
  } else if (value.length > 12) {
    errors.push('lineslip no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineLineslip>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaMarineLineslip>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaMarineLineslip>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaMarineLineslip>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaMarineLineslip>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaMarineLineslip>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<EmeaMarineLineslip>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkQuantity(rec: Partial<EmeaMarineLineslip>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaMarineLineslip>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaMarineLineslip>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkInsuredName(rec: Partial<EmeaMarineLineslip>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaMarineLineslip>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateEmeaMarineLineslip(rec: Partial<EmeaMarineLineslip>): string[] {
  const errors: string[] = [];
  checkLineslipNo(rec, errors);
  checkMarineRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkCountryCode(rec, errors);
  checkContainerCount(rec, errors);
  checkSettlementDate(rec, errors);
  checkNetAmount(rec, errors);
  checkQuantity(rec, errors);
  checkPerilCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkInsuredName(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

function checkQuantity2(rec: Partial<EmeaMarineLineslip>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

/** Emea marine lineslip validates so finance can reconcile. */
export function isEmeaMarineLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

