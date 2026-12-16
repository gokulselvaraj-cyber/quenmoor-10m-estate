// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-container - for the claims handler queue

import { ApacOffshoreContainer } from './apac-offshore-container.model';

function checkContainerNo(rec: Partial<ApacOffshoreContainer>, errors: string[]): void {
  const value = rec.containerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('container no is required');
  } else if (value.length > 12) {
    errors.push('container no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<ApacOffshoreContainer>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 16) {
    errors.push('offshore ref must be at most 16 characters');
  }
}

function checkRatePct(rec: Partial<ApacOffshoreContainer>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacOffshoreContainer>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<ApacOffshoreContainer>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacOffshoreContainer>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkNetAmount(rec: Partial<ApacOffshoreContainer>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkSumInsured(rec: Partial<ApacOffshoreContainer>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkInsuredName(rec: Partial<ApacOffshoreContainer>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacOffshoreContainer>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<ApacOffshoreContainer>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<ApacOffshoreContainer>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkPriority(rec: Partial<ApacOffshoreContainer>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

export function validateApacOffshoreContainer(rec: Partial<ApacOffshoreContainer>): string[] {
  const errors: string[] = [];
  checkContainerNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkRatePct(rec, errors);
  checkApprovedFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkContactEmail(rec, errors);
  checkNetAmount(rec, errors);
  checkSumInsured(rec, errors);
  checkInsuredName(rec, errors);
  checkCreatedTs(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCountryCode(rec, errors);
  checkPriority(rec, errors);
  return errors;
}

