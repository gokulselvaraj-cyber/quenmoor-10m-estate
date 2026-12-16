// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-container - for the claims handler queue

import { LiabilityContainer } from './liability-container.model';

function checkContainerNo(rec: Partial<LiabilityContainer>, errors: string[]): void {
  const value = rec.containerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('container no is required');
  } else if (value.length > 12) {
    errors.push('container no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityContainer>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 16) {
    errors.push('liability ref must be at most 16 characters');
  }
}

function checkInsuredName(rec: Partial<LiabilityContainer>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkLienFlag(rec: Partial<LiabilityContainer>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRemarks(rec: Partial<LiabilityContainer>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkPerilCode(rec: Partial<LiabilityContainer>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkSettlementDate(rec: Partial<LiabilityContainer>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCurrencyCode(rec: Partial<LiabilityContainer>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkVoyageRef(rec: Partial<LiabilityContainer>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkEffectiveDate(rec: Partial<LiabilityContainer>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<LiabilityContainer>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkExpiryDate(rec: Partial<LiabilityContainer>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<LiabilityContainer>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateLiabilityContainer(rec: Partial<LiabilityContainer>): string[] {
  const errors: string[] = [];
  checkContainerNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkInsuredName(rec, errors);
  checkLienFlag(rec, errors);
  checkRemarks(rec, errors);
  checkPerilCode(rec, errors);
  checkSettlementDate(rec, errors);
  checkCurrencyCode(rec, errors);
  checkVoyageRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkStatusCode(rec, errors);
  checkExpiryDate(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

