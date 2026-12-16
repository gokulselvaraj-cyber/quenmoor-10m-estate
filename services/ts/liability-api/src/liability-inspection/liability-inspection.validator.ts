// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-inspection - so finance can reconcile

import { LiabilityInspection } from './liability-inspection.model';

function checkInspectionNo(rec: Partial<LiabilityInspection>, errors: string[]): void {
  const value = rec.inspectionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('inspection no is required');
  } else if (value.length > 12) {
    errors.push('inspection no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityInspection>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkNetAmount(rec: Partial<LiabilityInspection>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkCountryCode(rec: Partial<LiabilityInspection>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkCurrencyCode(rec: Partial<LiabilityInspection>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkUpdatedTs(rec: Partial<LiabilityInspection>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<LiabilityInspection>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkCargoClass(rec: Partial<LiabilityInspection>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkSurveyorRef(rec: Partial<LiabilityInspection>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkReserveAmount(rec: Partial<LiabilityInspection>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

export function validateLiabilityInspection(rec: Partial<LiabilityInspection>): string[] {
  const errors: string[] = [];
  checkInspectionNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkNetAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkCurrencyCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkApprovedFlag(rec, errors);
  checkCargoClass(rec, errors);
  checkSurveyorRef(rec, errors);
  checkReserveAmount(rec, errors);
  return errors;
}

function checkCargoClass2(rec: Partial<LiabilityInspection>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkApprovedFlag2(rec: Partial<LiabilityInspection>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkApprovedFlag3(rec: Partial<LiabilityInspection>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkInspectionNo2(rec: Partial<LiabilityInspection>, errors: string[]): void {
  const value = rec.inspectionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('inspection no is required');
  } else if (value.length > 12) {
    errors.push('inspection no must be at most 12 characters');
  }
}

