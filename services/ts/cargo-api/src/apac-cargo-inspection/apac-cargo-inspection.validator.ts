// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-inspection - for the quarter-end accrual

import { ApacCargoInspection } from './apac-cargo-inspection.model';

function checkInspectionNo(rec: Partial<ApacCargoInspection>, errors: string[]): void {
  const value = rec.inspectionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('inspection no is required');
  } else if (value.length > 12) {
    errors.push('inspection no must be at most 12 characters');
  }
}

function checkCargoRef(rec: Partial<ApacCargoInspection>, errors: string[]): void {
  const value = rec.cargoRef;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo ref is required');
  } else if (value.length > 12) {
    errors.push('cargo ref must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<ApacCargoInspection>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacCargoInspection>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSurveyorRef(rec: Partial<ApacCargoInspection>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCountryCode(rec: Partial<ApacCargoInspection>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacCargoInspection>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacCargoInspection>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkBrokerRef(rec: Partial<ApacCargoInspection>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacCargoInspection>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkRemarks(rec: Partial<ApacCargoInspection>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

export function validateApacCargoInspection(rec: Partial<ApacCargoInspection>): string[] {
  const errors: string[] = [];
  checkInspectionNo(rec, errors);
  checkCargoRef(rec, errors);
  checkRatePct(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCountryCode(rec, errors);
  checkReserveAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkBrokerRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkRemarks(rec, errors);
  return errors;
}

