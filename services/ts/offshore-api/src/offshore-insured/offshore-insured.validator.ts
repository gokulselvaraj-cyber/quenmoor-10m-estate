// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-insured - when the vessel changes flag

import { OffshoreInsured } from './offshore-insured.model';

function checkInsuredNo(rec: Partial<OffshoreInsured>, errors: string[]): void {
  const value = rec.insuredNo;
  if (value === undefined || value.trim() === '') {
    errors.push('insured no is required');
  } else if (value.length > 12) {
    errors.push('insured no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<OffshoreInsured>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkSumInsured(rec: Partial<OffshoreInsured>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkContainerCount(rec: Partial<OffshoreInsured>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkContactEmail(rec: Partial<OffshoreInsured>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkReserveAmount(rec: Partial<OffshoreInsured>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCountryCode(rec: Partial<OffshoreInsured>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkApprovedFlag(rec: Partial<OffshoreInsured>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCargoClass(rec: Partial<OffshoreInsured>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkEffectiveDate(rec: Partial<OffshoreInsured>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<OffshoreInsured>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<OffshoreInsured>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

export function validateOffshoreInsured(rec: Partial<OffshoreInsured>): string[] {
  const errors: string[] = [];
  checkInsuredNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkSumInsured(rec, errors);
  checkContainerCount(rec, errors);
  checkContactEmail(rec, errors);
  checkReserveAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCargoClass(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCreatedBy(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

