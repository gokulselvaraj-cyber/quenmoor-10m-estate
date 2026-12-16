// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-invoice - for the claims handler queue

import { EmeaOffshoreInvoice } from './emea-offshore-invoice.model';

function checkInvoiceNo(rec: Partial<EmeaOffshoreInvoice>, errors: string[]): void {
  const value = rec.invoiceNo;
  if (value === undefined || value.trim() === '') {
    errors.push('invoice no is required');
  } else if (value.length > 12) {
    errors.push('invoice no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreInvoice>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaOffshoreInvoice>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<EmeaOffshoreInvoice>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaOffshoreInvoice>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkExpiryDate(rec: Partial<EmeaOffshoreInvoice>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkVesselName(rec: Partial<EmeaOffshoreInvoice>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaOffshoreInvoice>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkLineCount(rec: Partial<EmeaOffshoreInvoice>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkPriority(rec: Partial<EmeaOffshoreInvoice>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

export function validateEmeaOffshoreInvoice(rec: Partial<EmeaOffshoreInvoice>): string[] {
  const errors: string[] = [];
  checkInvoiceNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkVoyageRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkExpiryDate(rec, errors);
  checkVesselName(rec, errors);
  checkLienFlag(rec, errors);
  checkLineCount(rec, errors);
  checkPriority(rec, errors);
  return errors;
}

