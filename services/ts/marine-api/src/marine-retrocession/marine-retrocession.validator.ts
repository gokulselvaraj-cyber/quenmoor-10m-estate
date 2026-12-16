// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-retrocession - for the monthly bordereau

import { MarineRetrocession } from './marine-retrocession.model';

function checkRetrocessionNo(rec: Partial<MarineRetrocession>, errors: string[]): void {
  const value = rec.retrocessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('retrocession no is required');
  } else if (value.length > 12) {
    errors.push('retrocession no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<MarineRetrocession>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<MarineRetrocession>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkInsuredName(rec: Partial<MarineRetrocession>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkLienFlag(rec: Partial<MarineRetrocession>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSettlementDate(rec: Partial<MarineRetrocession>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCountryCode(rec: Partial<MarineRetrocession>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkBrokerRef(rec: Partial<MarineRetrocession>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkNetAmount(rec: Partial<MarineRetrocession>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkRemarks(rec: Partial<MarineRetrocession>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCreatedBy(rec: Partial<MarineRetrocession>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

export function validateMarineRetrocession(rec: Partial<MarineRetrocession>): string[] {
  const errors: string[] = [];
  checkRetrocessionNo(rec, errors);
  checkMarineRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkInsuredName(rec, errors);
  checkLienFlag(rec, errors);
  checkSettlementDate(rec, errors);
  checkCountryCode(rec, errors);
  checkBrokerRef(rec, errors);
  checkNetAmount(rec, errors);
  checkRemarks(rec, errors);
  checkCreatedBy(rec, errors);
  return errors;
}

