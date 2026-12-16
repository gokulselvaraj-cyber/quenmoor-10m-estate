// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-quote - when the vessel changes flag

import { OffshoreQuote } from './offshore-quote.model';

function checkQuoteNo(rec: Partial<OffshoreQuote>, errors: string[]): void {
  const value = rec.quoteNo;
  if (value === undefined || value.trim() === '') {
    errors.push('quote no is required');
  } else if (value.length > 12) {
    errors.push('quote no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<OffshoreQuote>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkDeductibleAmount(rec: Partial<OffshoreQuote>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkVesselName(rec: Partial<OffshoreQuote>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkInsuredName(rec: Partial<OffshoreQuote>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkApprovedFlag(rec: Partial<OffshoreQuote>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSumInsured(rec: Partial<OffshoreQuote>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkQuantity(rec: Partial<OffshoreQuote>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkCreatedTs(rec: Partial<OffshoreQuote>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<OffshoreQuote>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<OffshoreQuote>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<OffshoreQuote>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

export function validateOffshoreQuote(rec: Partial<OffshoreQuote>): string[] {
  const errors: string[] = [];
  checkQuoteNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkVesselName(rec, errors);
  checkInsuredName(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSumInsured(rec, errors);
  checkQuantity(rec, errors);
  checkCreatedTs(rec, errors);
  checkEffectiveDate(rec, errors);
  checkTaxAmount(rec, errors);
  checkPortOfDischarge(rec, errors);
  return errors;
}

