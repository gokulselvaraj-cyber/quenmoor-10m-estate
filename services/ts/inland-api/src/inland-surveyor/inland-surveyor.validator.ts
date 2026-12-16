// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-surveyor - before it reaches the ledger

import { InlandSurveyor } from './inland-surveyor.model';

function checkSurveyorNo(rec: Partial<InlandSurveyor>, errors: string[]): void {
  const value = rec.surveyorNo;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor no is required');
  } else if (value.length > 12) {
    errors.push('surveyor no must be at most 12 characters');
  }
}

function checkInlandRef(rec: Partial<InlandSurveyor>, errors: string[]): void {
  const value = rec.inlandRef;
  if (value === undefined || value.trim() === '') {
    errors.push('inland ref is required');
  } else if (value.length > 16) {
    errors.push('inland ref must be at most 16 characters');
  }
}

function checkLienFlag(rec: Partial<InlandSurveyor>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkQuantity(rec: Partial<InlandSurveyor>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkInsuredName(rec: Partial<InlandSurveyor>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkBrokerRef(rec: Partial<InlandSurveyor>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkRemarks(rec: Partial<InlandSurveyor>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkTreatyRef(rec: Partial<InlandSurveyor>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<InlandSurveyor>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateInlandSurveyor(rec: Partial<InlandSurveyor>): string[] {
  const errors: string[] = [];
  checkSurveyorNo(rec, errors);
  checkInlandRef(rec, errors);
  checkLienFlag(rec, errors);
  checkQuantity(rec, errors);
  checkInsuredName(rec, errors);
  checkBrokerRef(rec, errors);
  checkRemarks(rec, errors);
  checkTreatyRef(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

