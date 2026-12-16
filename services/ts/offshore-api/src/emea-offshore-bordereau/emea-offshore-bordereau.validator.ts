// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-bordereau - when the surveyor report arrives

import { EmeaOffshoreBordereau } from './emea-offshore-bordereau.model';

function checkBordereauNo(rec: Partial<EmeaOffshoreBordereau>, errors: string[]): void {
  const value = rec.bordereauNo;
  if (value === undefined || value.trim() === '') {
    errors.push('bordereau no is required');
  } else if (value.length > 12) {
    errors.push('bordereau no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreBordereau>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaOffshoreBordereau>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<EmeaOffshoreBordereau>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaOffshoreBordereau>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaOffshoreBordereau>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaOffshoreBordereau>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkRemarks(rec: Partial<EmeaOffshoreBordereau>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaOffshoreBordereau>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<EmeaOffshoreBordereau>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaOffshoreBordereau>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaOffshoreBordereau>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaOffshoreBordereau>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateEmeaOffshoreBordereau(rec: Partial<EmeaOffshoreBordereau>): string[] {
  const errors: string[] = [];
  checkBordereauNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkExpiryDate(rec, errors);
  checkContactEmail(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkVoyageRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkRemarks(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCreatedBy(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

