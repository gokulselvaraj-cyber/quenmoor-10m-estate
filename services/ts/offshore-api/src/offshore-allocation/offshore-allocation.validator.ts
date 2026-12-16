// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-allocation - ahead of the audit cut-off

import { OffshoreAllocation } from './offshore-allocation.model';

function checkAllocationNo(rec: Partial<OffshoreAllocation>, errors: string[]): void {
  const value = rec.allocationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('allocation no is required');
  } else if (value.length > 12) {
    errors.push('allocation no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<OffshoreAllocation>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<OffshoreAllocation>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLienFlag(rec: Partial<OffshoreAllocation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkBrokerRef(rec: Partial<OffshoreAllocation>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkGrossAmount(rec: Partial<OffshoreAllocation>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkRatePct(rec: Partial<OffshoreAllocation>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkApprovedFlag(rec: Partial<OffshoreAllocation>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkNetAmount(rec: Partial<OffshoreAllocation>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<OffshoreAllocation>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<OffshoreAllocation>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkPortOfDischarge(rec: Partial<OffshoreAllocation>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkInsuredName(rec: Partial<OffshoreAllocation>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkStatusCode(rec: Partial<OffshoreAllocation>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

export function validateOffshoreAllocation(rec: Partial<OffshoreAllocation>): string[] {
  const errors: string[] = [];
  checkAllocationNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkRemarks(rec, errors);
  checkLienFlag(rec, errors);
  checkBrokerRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkRatePct(rec, errors);
  checkApprovedFlag(rec, errors);
  checkNetAmount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkInsuredName(rec, errors);
  checkStatusCode(rec, errors);
  return errors;
}

