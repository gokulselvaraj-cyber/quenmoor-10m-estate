// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-invoice - for sanction screening

import { ApacReinsuranceInvoice } from './apac-reinsurance-invoice.model';

function checkInvoiceNo(rec: Partial<ApacReinsuranceInvoice>, errors: string[]): void {
  const value = rec.invoiceNo;
  if (value === undefined || value.trim() === '') {
    errors.push('invoice no is required');
  } else if (value.length > 12) {
    errors.push('invoice no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceInvoice>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 10) {
    errors.push('reinsurance ref must be at most 10 characters');
  }
}

function checkContainerCount(rec: Partial<ApacReinsuranceInvoice>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacReinsuranceInvoice>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkLineCount(rec: Partial<ApacReinsuranceInvoice>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkRemarks(rec: Partial<ApacReinsuranceInvoice>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacReinsuranceInvoice>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<ApacReinsuranceInvoice>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkReserveAmount(rec: Partial<ApacReinsuranceInvoice>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ApacReinsuranceInvoice>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateApacReinsuranceInvoice(rec: Partial<ApacReinsuranceInvoice>): string[] {
  const errors: string[] = [];
  checkInvoiceNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkContainerCount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkLineCount(rec, errors);
  checkRemarks(rec, errors);
  checkTreatyRef(rec, errors);
  checkLienFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

