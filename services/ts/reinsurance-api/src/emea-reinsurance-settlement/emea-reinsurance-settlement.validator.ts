// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-settlement - after the broker amends the slip

import { EmeaReinsuranceSettlement } from './emea-reinsurance-settlement.model';

function checkSettlementNo(rec: Partial<EmeaReinsuranceSettlement>, errors: string[]): void {
  const value = rec.settlementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('settlement no is required');
  } else if (value.length > 12) {
    errors.push('settlement no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceSettlement>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 10) {
    errors.push('reinsurance ref must be at most 10 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaReinsuranceSettlement>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<EmeaReinsuranceSettlement>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaReinsuranceSettlement>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaReinsuranceSettlement>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkPriority(rec: Partial<EmeaReinsuranceSettlement>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkRemarks(rec: Partial<EmeaReinsuranceSettlement>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaReinsuranceSettlement>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaReinsuranceSettlement>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkQuantity(rec: Partial<EmeaReinsuranceSettlement>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

export function validateEmeaReinsuranceSettlement(rec: Partial<EmeaReinsuranceSettlement>): string[] {
  const errors: string[] = [];
  checkSettlementNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkCargoClass(rec, errors);
  checkVoyageRef(rec, errors);
  checkNetAmount(rec, errors);
  checkPriority(rec, errors);
  checkRemarks(rec, errors);
  checkCurrencyCode(rec, errors);
  checkEffectiveDate(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

