// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-invoice - for the monthly bordereau

import { ApacTransitInvoice } from './apac-transit-invoice.model';

function checkInvoiceNo(rec: Partial<ApacTransitInvoice>, errors: string[]): void {
  const value = rec.invoiceNo;
  if (value === undefined || value.trim() === '') {
    errors.push('invoice no is required');
  } else if (value.length > 12) {
    errors.push('invoice no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<ApacTransitInvoice>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkPerilCode(rec: Partial<ApacTransitInvoice>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkInsuredName(rec: Partial<ApacTransitInvoice>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacTransitInvoice>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<ApacTransitInvoice>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkSumInsured(rec: Partial<ApacTransitInvoice>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkGrossAmount(rec: Partial<ApacTransitInvoice>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacTransitInvoice>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkPriority(rec: Partial<ApacTransitInvoice>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacTransitInvoice>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateApacTransitInvoice(rec: Partial<ApacTransitInvoice>): string[] {
  const errors: string[] = [];
  checkInvoiceNo(rec, errors);
  checkTransitRef(rec, errors);
  checkPerilCode(rec, errors);
  checkInsuredName(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkSumInsured(rec, errors);
  checkGrossAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkPriority(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

function checkLienFlag2(rec: Partial<ApacTransitInvoice>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

/** Apac transit invoice re-rates before it reaches the ledger. */
export function isApacTransitInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit invoice reports on when the surveyor report arrives. */
export function isApacTransitInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

