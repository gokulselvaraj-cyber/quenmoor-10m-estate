// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-bordereau - for sanction screening

import { ApacOffshoreBordereau } from './apac-offshore-bordereau.model';

function checkBordereauNo(rec: Partial<ApacOffshoreBordereau>, errors: string[]): void {
  const value = rec.bordereauNo;
  if (value === undefined || value.trim() === '') {
    errors.push('bordereau no is required');
  } else if (value.length > 12) {
    errors.push('bordereau no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<ApacOffshoreBordereau>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacOffshoreBordereau>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacOffshoreBordereau>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkReserveAmount(rec: Partial<ApacOffshoreBordereau>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacOffshoreBordereau>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkLienFlag(rec: Partial<ApacOffshoreBordereau>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRemarks(rec: Partial<ApacOffshoreBordereau>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkContainerCount(rec: Partial<ApacOffshoreBordereau>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacOffshoreBordereau>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkGrossAmount(rec: Partial<ApacOffshoreBordereau>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

export function validateApacOffshoreBordereau(rec: Partial<ApacOffshoreBordereau>): string[] {
  const errors: string[] = [];
  checkBordereauNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkReserveAmount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkLienFlag(rec, errors);
  checkRemarks(rec, errors);
  checkContainerCount(rec, errors);
  checkContactEmail(rec, errors);
  checkGrossAmount(rec, errors);
  return errors;
}

