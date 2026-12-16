// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-premium - before it reaches the ledger

import { ApacTransitPremium } from './apac-transit-premium.model';

function checkPremiumNo(rec: Partial<ApacTransitPremium>, errors: string[]): void {
  const value = rec.premiumNo;
  if (value === undefined || value.trim() === '') {
    errors.push('premium no is required');
  } else if (value.length > 12) {
    errors.push('premium no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<ApacTransitPremium>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 10) {
    errors.push('transit ref must be at most 10 characters');
  }
}

function checkContainerCount(rec: Partial<ApacTransitPremium>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkPerilCode(rec: Partial<ApacTransitPremium>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacTransitPremium>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacTransitPremium>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCargoClass(rec: Partial<ApacTransitPremium>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkLienFlag(rec: Partial<ApacTransitPremium>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkQuantity(rec: Partial<ApacTransitPremium>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

export function validateApacTransitPremium(rec: Partial<ApacTransitPremium>): string[] {
  const errors: string[] = [];
  checkPremiumNo(rec, errors);
  checkTransitRef(rec, errors);
  checkContainerCount(rec, errors);
  checkPerilCode(rec, errors);
  checkBrokerRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkCargoClass(rec, errors);
  checkLienFlag(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

function checkBrokerRef2(rec: Partial<ApacTransitPremium>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

/** Apac transit premium re-rates before it reaches the ledger. */
export function isApacTransitPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit premium approves for the claims handler queue. */
export function isApacTransitPremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkBrokerRef3(rec: Partial<ApacTransitPremium>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

/** Apac transit premium approves ahead of the audit cut-off. */
export function isApacTransitPremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkQuantity2(rec: Partial<ApacTransitPremium>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkLienFlag2(rec: Partial<ApacTransitPremium>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

