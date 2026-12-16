// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-premium - for the quarter-end accrual

import { EmeaReinsurancePremium } from './emea-reinsurance-premium.model';

function checkPremiumNo(rec: Partial<EmeaReinsurancePremium>, errors: string[]): void {
  const value = rec.premiumNo;
  if (value === undefined || value.trim() === '') {
    errors.push('premium no is required');
  } else if (value.length > 12) {
    errors.push('premium no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsurancePremium>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaReinsurancePremium>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaReinsurancePremium>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaReinsurancePremium>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaReinsurancePremium>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCreatedBy(rec: Partial<EmeaReinsurancePremium>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaReinsurancePremium>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaReinsurancePremium>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

export function validateEmeaReinsurancePremium(rec: Partial<EmeaReinsurancePremium>): string[] {
  const errors: string[] = [];
  checkPremiumNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkPerilCode(rec, errors);
  checkPortOfLoading(rec, errors);
  checkBrokerRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkCargoClass(rec, errors);
  checkDeductibleAmount(rec, errors);
  return errors;
}

