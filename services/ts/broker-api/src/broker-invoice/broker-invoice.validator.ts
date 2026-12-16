// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-invoice - for the claims handler queue

import { BrokerInvoice } from './broker-invoice.model';

function checkInvoiceNo(rec: Partial<BrokerInvoice>, errors: string[]): void {
  const value = rec.invoiceNo;
  if (value === undefined || value.trim() === '') {
    errors.push('invoice no is required');
  } else if (value.length > 12) {
    errors.push('invoice no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerInvoice>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkUpdatedTs(rec: Partial<BrokerInvoice>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<BrokerInvoice>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPriority(rec: Partial<BrokerInvoice>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkCurrencyCode(rec: Partial<BrokerInvoice>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkGrossAmount(rec: Partial<BrokerInvoice>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkLienFlag(rec: Partial<BrokerInvoice>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCountryCode(rec: Partial<BrokerInvoice>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkApprovedFlag(rec: Partial<BrokerInvoice>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLineCount(rec: Partial<BrokerInvoice>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

export function validateBrokerInvoice(rec: Partial<BrokerInvoice>): string[] {
  const errors: string[] = [];
  checkInvoiceNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPriority(rec, errors);
  checkCurrencyCode(rec, errors);
  checkGrossAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkCountryCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkLineCount(rec, errors);
  return errors;
}

