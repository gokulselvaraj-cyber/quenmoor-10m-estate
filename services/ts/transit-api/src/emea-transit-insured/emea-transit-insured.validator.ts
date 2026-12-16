// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-insured - ahead of the audit cut-off

import { EmeaTransitInsured } from './emea-transit-insured.model';

function checkInsuredNo(rec: Partial<EmeaTransitInsured>, errors: string[]): void {
  const value = rec.insuredNo;
  if (value === undefined || value.trim() === '') {
    errors.push('insured no is required');
  } else if (value.length > 12) {
    errors.push('insured no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitInsured>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 12) {
    errors.push('transit ref must be at most 12 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaTransitInsured>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaTransitInsured>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaTransitInsured>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaTransitInsured>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaTransitInsured>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaTransitInsured>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaTransitInsured>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

export function validateEmeaTransitInsured(rec: Partial<EmeaTransitInsured>): string[] {
  const errors: string[] = [];
  checkInsuredNo(rec, errors);
  checkTransitRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkPerilCode(rec, errors);
  checkTreatyRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkContainerCount(rec, errors);
  checkEffectiveDate(rec, errors);
  return errors;
}

