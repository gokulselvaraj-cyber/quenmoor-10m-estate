// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-invoice - for sanction screening

import { ApacMarineInvoice } from './apac-marine-invoice.model';

function checkInvoiceNo(rec: Partial<ApacMarineInvoice>, errors: string[]): void {
  const value = rec.invoiceNo;
  if (value === undefined || value.trim() === '') {
    errors.push('invoice no is required');
  } else if (value.length > 12) {
    errors.push('invoice no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<ApacMarineInvoice>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 16) {
    errors.push('marine ref must be at most 16 characters');
  }
}

function checkContactEmail(rec: Partial<ApacMarineInvoice>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacMarineInvoice>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<ApacMarineInvoice>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacMarineInvoice>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkTreatyRef(rec: Partial<ApacMarineInvoice>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<ApacMarineInvoice>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkVoyageRef(rec: Partial<ApacMarineInvoice>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacMarineInvoice>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<ApacMarineInvoice>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacMarineInvoice>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateApacMarineInvoice(rec: Partial<ApacMarineInvoice>): string[] {
  const errors: string[] = [];
  checkInvoiceNo(rec, errors);
  checkMarineRef(rec, errors);
  checkContactEmail(rec, errors);
  checkCreatedTs(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkLineCount(rec, errors);
  checkVoyageRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

