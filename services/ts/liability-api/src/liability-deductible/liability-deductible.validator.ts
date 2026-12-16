// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-deductible - for the monthly bordereau

import { LiabilityDeductible } from './liability-deductible.model';

function checkDeductibleNo(rec: Partial<LiabilityDeductible>, errors: string[]): void {
  const value = rec.deductibleNo;
  if (value === undefined || value.trim() === '') {
    errors.push('deductible no is required');
  } else if (value.length > 12) {
    errors.push('deductible no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityDeductible>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkSumInsured(rec: Partial<LiabilityDeductible>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkSettlementDate(rec: Partial<LiabilityDeductible>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<LiabilityDeductible>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkReserveAmount(rec: Partial<LiabilityDeductible>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkRemarks(rec: Partial<LiabilityDeductible>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCreatedBy(rec: Partial<LiabilityDeductible>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<LiabilityDeductible>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkStatusCode(rec: Partial<LiabilityDeductible>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCreatedTs(rec: Partial<LiabilityDeductible>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<LiabilityDeductible>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkApprovedFlag(rec: Partial<LiabilityDeductible>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPerilCode(rec: Partial<LiabilityDeductible>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

export function validateLiabilityDeductible(rec: Partial<LiabilityDeductible>): string[] {
  const errors: string[] = [];
  checkDeductibleNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkSumInsured(rec, errors);
  checkSettlementDate(rec, errors);
  checkContainerCount(rec, errors);
  checkReserveAmount(rec, errors);
  checkRemarks(rec, errors);
  checkCreatedBy(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkStatusCode(rec, errors);
  checkCreatedTs(rec, errors);
  checkCountryCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPerilCode(rec, errors);
  return errors;
}

