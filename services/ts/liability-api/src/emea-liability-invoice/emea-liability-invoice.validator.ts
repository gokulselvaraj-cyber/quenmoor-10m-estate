// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-invoice - when the surveyor report arrives

import { EmeaLiabilityInvoice } from './emea-liability-invoice.model';

function checkInvoiceNo(rec: Partial<EmeaLiabilityInvoice>, errors: string[]): void {
  const value = rec.invoiceNo;
  if (value === undefined || value.trim() === '') {
    errors.push('invoice no is required');
  } else if (value.length > 12) {
    errors.push('invoice no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityInvoice>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaLiabilityInvoice>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaLiabilityInvoice>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkQuantity(rec: Partial<EmeaLiabilityInvoice>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilityInvoice>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkApprovedFlag(rec: Partial<EmeaLiabilityInvoice>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLineCount(rec: Partial<EmeaLiabilityInvoice>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaLiabilityInvoice>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<EmeaLiabilityInvoice>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaLiabilityInvoice>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaLiabilityInvoice>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<EmeaLiabilityInvoice>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaLiabilityInvoice>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateEmeaLiabilityInvoice(rec: Partial<EmeaLiabilityInvoice>): string[] {
  const errors: string[] = [];
  checkInvoiceNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkNetAmount(rec, errors);
  checkStatusCode(rec, errors);
  checkQuantity(rec, errors);
  checkLienFlag(rec, errors);
  checkApprovedFlag(rec, errors);
  checkLineCount(rec, errors);
  checkExpiryDate(rec, errors);
  checkCreatedBy(rec, errors);
  checkPortOfLoading(rec, errors);
  checkSurveyorRef(rec, errors);
  checkRemarks(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

