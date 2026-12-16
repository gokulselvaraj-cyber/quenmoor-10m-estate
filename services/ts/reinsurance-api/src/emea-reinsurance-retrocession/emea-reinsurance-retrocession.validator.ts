// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-retrocession - when the vessel changes flag

import { EmeaReinsuranceRetrocession } from './emea-reinsurance-retrocession.model';

function checkRetrocessionNo(rec: Partial<EmeaReinsuranceRetrocession>, errors: string[]): void {
  const value = rec.retrocessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('retrocession no is required');
  } else if (value.length > 12) {
    errors.push('retrocession no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceRetrocession>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaReinsuranceRetrocession>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkContainerCount(rec: Partial<EmeaReinsuranceRetrocession>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaReinsuranceRetrocession>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<EmeaReinsuranceRetrocession>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkQuantity(rec: Partial<EmeaReinsuranceRetrocession>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkUpdatedTs(rec: Partial<EmeaReinsuranceRetrocession>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkRemarks(rec: Partial<EmeaReinsuranceRetrocession>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaReinsuranceRetrocession>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkStatusCode(rec: Partial<EmeaReinsuranceRetrocession>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaReinsuranceRetrocession>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

export function validateEmeaReinsuranceRetrocession(rec: Partial<EmeaReinsuranceRetrocession>): string[] {
  const errors: string[] = [];
  checkRetrocessionNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkCreatedTs(rec, errors);
  checkCurrencyCode(rec, errors);
  checkQuantity(rec, errors);
  checkUpdatedTs(rec, errors);
  checkRemarks(rec, errors);
  checkPortOfLoading(rec, errors);
  checkStatusCode(rec, errors);
  checkEffectiveDate(rec, errors);
  return errors;
}

