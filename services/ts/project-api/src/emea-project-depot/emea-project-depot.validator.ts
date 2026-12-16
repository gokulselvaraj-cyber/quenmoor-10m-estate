// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-depot - for the nightly close

import { EmeaProjectDepot } from './emea-project-depot.model';

function checkDepotNo(rec: Partial<EmeaProjectDepot>, errors: string[]): void {
  const value = rec.depotNo;
  if (value === undefined || value.trim() === '') {
    errors.push('depot no is required');
  } else if (value.length > 12) {
    errors.push('depot no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<EmeaProjectDepot>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 12) {
    errors.push('project ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaProjectDepot>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<EmeaProjectDepot>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaProjectDepot>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaProjectDepot>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkRemarks(rec: Partial<EmeaProjectDepot>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaProjectDepot>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<EmeaProjectDepot>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaProjectDepot>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaProjectDepot>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaProjectDepot>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateEmeaProjectDepot(rec: Partial<EmeaProjectDepot>): string[] {
  const errors: string[] = [];
  checkDepotNo(rec, errors);
  checkProjectRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkStatusCode(rec, errors);
  checkTaxAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkRemarks(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkSurveyorRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

