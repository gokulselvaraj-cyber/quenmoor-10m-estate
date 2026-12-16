// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-voyage - for the nightly close

import { EmeaMarineVoyage } from './emea-marine-voyage.model';

function checkVoyageNo(rec: Partial<EmeaMarineVoyage>, errors: string[]): void {
  const value = rec.voyageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage no is required');
  } else if (value.length > 12) {
    errors.push('voyage no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineVoyage>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 10) {
    errors.push('marine ref must be at most 10 characters');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaMarineVoyage>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaMarineVoyage>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaMarineVoyage>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkNetAmount(rec: Partial<EmeaMarineVoyage>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaMarineVoyage>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkSumInsured(rec: Partial<EmeaMarineVoyage>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaMarineVoyage>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<EmeaMarineVoyage>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaMarineVoyage>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaMarineVoyage>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCreatedTs(rec: Partial<EmeaMarineVoyage>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

export function validateEmeaMarineVoyage(rec: Partial<EmeaMarineVoyage>): string[] {
  const errors: string[] = [];
  checkVoyageNo(rec, errors);
  checkMarineRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkGrossAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkNetAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkSumInsured(rec, errors);
  checkEffectiveDate(rec, errors);
  checkTaxAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCreatedTs(rec, errors);
  return errors;
}

