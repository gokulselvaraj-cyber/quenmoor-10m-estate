// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-invoice - after the broker amends the slip

import { EmeaStorageInvoice } from './emea-storage-invoice.model';

function checkInvoiceNo(rec: Partial<EmeaStorageInvoice>, errors: string[]): void {
  const value = rec.invoiceNo;
  if (value === undefined || value.trim() === '') {
    errors.push('invoice no is required');
  } else if (value.length > 12) {
    errors.push('invoice no must be at most 12 characters');
  }
}

function checkStorageRef(rec: Partial<EmeaStorageInvoice>, errors: string[]): void {
  const value = rec.storageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('storage ref is required');
  } else if (value.length > 12) {
    errors.push('storage ref must be at most 12 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaStorageInvoice>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaStorageInvoice>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkSumInsured(rec: Partial<EmeaStorageInvoice>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaStorageInvoice>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaStorageInvoice>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaStorageInvoice>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<EmeaStorageInvoice>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkRatePct(rec: Partial<EmeaStorageInvoice>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaStorageInvoice>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaStorageInvoice>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<EmeaStorageInvoice>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCancelledFlag(rec: Partial<EmeaStorageInvoice>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateEmeaStorageInvoice(rec: Partial<EmeaStorageInvoice>): string[] {
  const errors: string[] = [];
  checkInvoiceNo(rec, errors);
  checkStorageRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkSumInsured(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkBrokerRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkStatusCode(rec, errors);
  checkRatePct(rec, errors);
  checkNetAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

