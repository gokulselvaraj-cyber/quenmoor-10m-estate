// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-warranty - for the claims handler queue

import { ApacBrokerWarranty } from './apac-broker-warranty.model';

function checkWarrantyNo(rec: Partial<ApacBrokerWarranty>, errors: string[]): void {
  const value = rec.warrantyNo;
  if (value === undefined || value.trim() === '') {
    errors.push('warranty no is required');
  } else if (value.length > 12) {
    errors.push('warranty no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerWarranty>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkSumInsured(rec: Partial<ApacBrokerWarranty>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkSettlementDate(rec: Partial<ApacBrokerWarranty>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<ApacBrokerWarranty>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<ApacBrokerWarranty>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkLineCount(rec: Partial<ApacBrokerWarranty>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkRemarks(rec: Partial<ApacBrokerWarranty>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLienFlag(rec: Partial<ApacBrokerWarranty>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkReserveAmount(rec: Partial<ApacBrokerWarranty>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkQuantity(rec: Partial<ApacBrokerWarranty>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

export function validateApacBrokerWarranty(rec: Partial<ApacBrokerWarranty>): string[] {
  const errors: string[] = [];
  checkWarrantyNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkSumInsured(rec, errors);
  checkSettlementDate(rec, errors);
  checkCreatedTs(rec, errors);
  checkContainerCount(rec, errors);
  checkLineCount(rec, errors);
  checkRemarks(rec, errors);
  checkLienFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

