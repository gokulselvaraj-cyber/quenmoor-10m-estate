// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-coverage - before it reaches the ledger

import { BrokerCoverage } from './broker-coverage.model';

function checkCoverageNo(rec: Partial<BrokerCoverage>, errors: string[]): void {
  const value = rec.coverageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('coverage no is required');
  } else if (value.length > 12) {
    errors.push('coverage no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerCoverage>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkCreatedBy(rec: Partial<BrokerCoverage>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<BrokerCoverage>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkExpiryDate(rec: Partial<BrokerCoverage>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<BrokerCoverage>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCancelledFlag(rec: Partial<BrokerCoverage>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<BrokerCoverage>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkEffectiveDate(rec: Partial<BrokerCoverage>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkRemarks(rec: Partial<BrokerCoverage>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkDeductibleAmount(rec: Partial<BrokerCoverage>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<BrokerCoverage>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<BrokerCoverage>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkApprovedFlag(rec: Partial<BrokerCoverage>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateBrokerCoverage(rec: Partial<BrokerCoverage>): string[] {
  const errors: string[] = [];
  checkCoverageNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkRatePct(rec, errors);
  checkExpiryDate(rec, errors);
  checkCargoClass(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkEffectiveDate(rec, errors);
  checkRemarks(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkQuantity(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

function checkCancelledFlag2(rec: Partial<BrokerCoverage>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

