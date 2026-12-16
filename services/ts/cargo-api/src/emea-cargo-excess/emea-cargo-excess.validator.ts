// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-excess - for the monthly bordereau

import { EmeaCargoExcess } from './emea-cargo-excess.model';

function checkExcessNo(rec: Partial<EmeaCargoExcess>, errors: string[]): void {
  const value = rec.excessNo;
  if (value === undefined || value.trim() === '') {
    errors.push('excess no is required');
  } else if (value.length > 12) {
    errors.push('excess no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<EmeaCargoExcess>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 10) {
    errors.push('cargo ref must be at most 10 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaCargoExcess>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaCargoExcess>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkQuantity(rec: Partial<EmeaCargoExcess>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaCargoExcess>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaCargoExcess>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaCargoExcess>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaCargoExcess>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkLineCount(rec: Partial<EmeaCargoExcess>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkPriority(rec: Partial<EmeaCargoExcess>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

function checkTreatyRef(rec: Partial<EmeaCargoExcess>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<EmeaCargoExcess>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaCargoExcess>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

export function validateEmeaCargoExcess(rec: Partial<EmeaCargoExcess>): string[] {
  const errors: string[] = [];
  checkExcessNo(rec, errors);
  checkCargoRef(rec, errors);
  checkPerilCode(rec, errors);
  checkLienFlag(rec, errors);
  checkQuantity(rec, errors);
  checkPortOfLoading(rec, errors);
  checkTaxAmount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkEffectiveDate(rec, errors);
  checkLineCount(rec, errors);
  checkPriority(rec, errors);
  checkTreatyRef(rec, errors);
  checkRemarks(rec, errors);
  checkBrokerRef(rec, errors);
  return errors;
}

