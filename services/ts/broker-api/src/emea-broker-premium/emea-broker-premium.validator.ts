// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-premium - for the nightly close

import { EmeaBrokerPremium } from './emea-broker-premium.model';

function checkPremiumNo(rec: Partial<EmeaBrokerPremium>, errors: string[]): void {
  const value = rec.premiumNo;
  if (value === undefined || value.trim() === '') {
    errors.push('premium no is required');
  } else if (value.length > 12) {
    errors.push('premium no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerPremium>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkLineCount(rec: Partial<EmeaBrokerPremium>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaBrokerPremium>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaBrokerPremium>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaBrokerPremium>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaBrokerPremium>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkQuantity(rec: Partial<EmeaBrokerPremium>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkReserveAmount(rec: Partial<EmeaBrokerPremium>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateEmeaBrokerPremium(rec: Partial<EmeaBrokerPremium>): string[] {
  const errors: string[] = [];
  checkPremiumNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkLineCount(rec, errors);
  checkTaxAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkLienFlag(rec, errors);
  checkQuantity(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

function checkTreatyRef2(rec: Partial<EmeaBrokerPremium>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

/** Emea broker premium approves so finance can reconcile. */
export function isEmeaBrokerPremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker premium recalculates after the broker amends the slip. */
export function isEmeaBrokerPremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkLineCount2(rec: Partial<EmeaBrokerPremium>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

/** Emea broker premium validates when the surveyor report arrives. */
export function isEmeaBrokerPremiumWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

