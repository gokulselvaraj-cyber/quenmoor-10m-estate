// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-invoice - for the monthly bordereau

import { ApacLiabilityInvoice } from './apac-liability-invoice.model';

function checkInvoiceNo(rec: Partial<ApacLiabilityInvoice>, errors: string[]): void {
  const value = rec.invoiceNo;
  if (value === undefined || value.trim() === '') {
    errors.push('invoice no is required');
  } else if (value.length > 12) {
    errors.push('invoice no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityInvoice>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacLiabilityInvoice>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacLiabilityInvoice>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacLiabilityInvoice>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacLiabilityInvoice>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<ApacLiabilityInvoice>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacLiabilityInvoice>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkGrossAmount(rec: Partial<ApacLiabilityInvoice>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

export function validateApacLiabilityInvoice(rec: Partial<ApacLiabilityInvoice>): string[] {
  const errors: string[] = [];
  checkInvoiceNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkTreatyRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCurrencyCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

function checkApprovedFlag2(rec: Partial<ApacLiabilityInvoice>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLiabilityRef2(rec: Partial<ApacLiabilityInvoice>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

