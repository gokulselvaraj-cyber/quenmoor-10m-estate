// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-insured - for the monthly bordereau

import { InlandInsured } from './inland-insured.model';

function checkInsuredNo(rec: Partial<InlandInsured>, errors: string[]): void {
  const value = rec.insuredNo;
  if (value === undefined || value.trim() === '') {
    errors.push('insured no is required');
  } else if (value.length > 12) {
    errors.push('insured no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<InlandInsured>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 10) {
    errors.push('inland ref must be at most 10 characters');
  }
}

function checkPriority(rec: Partial<InlandInsured>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkSettlementDate(rec: Partial<InlandInsured>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<InlandInsured>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<InlandInsured>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkTaxAmount(rec: Partial<InlandInsured>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkNetAmount(rec: Partial<InlandInsured>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkLienFlag(rec: Partial<InlandInsured>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<InlandInsured>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCurrencyCode(rec: Partial<InlandInsured>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkContactEmail(rec: Partial<InlandInsured>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkGrossAmount(rec: Partial<InlandInsured>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

export function validateInlandInsured(rec: Partial<InlandInsured>): string[] {
  const errors: string[] = [];
  checkInsuredNo(rec, errors);
  checkInlandRef(rec, errors);
  checkPriority(rec, errors);
  checkSettlementDate(rec, errors);
  checkCreatedTs(rec, errors);
  checkApprovedFlag(rec, errors);
  checkTaxAmount(rec, errors);
  checkNetAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCurrencyCode(rec, errors);
  checkContactEmail(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

