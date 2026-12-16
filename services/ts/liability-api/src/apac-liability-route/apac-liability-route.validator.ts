// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-route - for sanction screening

import { ApacLiabilityRoute } from './apac-liability-route.model';

function checkRouteNo(rec: Partial<ApacLiabilityRoute>, errors: string[]): void {
  const value = rec.routeNo;
  if (value === undefined || value.trim() === '') {
    errors.push('route no is required');
  } else if (value.length > 12) {
    errors.push('route no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityRoute>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkSurveyorRef(rec: Partial<ApacLiabilityRoute>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacLiabilityRoute>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkSumInsured(rec: Partial<ApacLiabilityRoute>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacLiabilityRoute>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkExpiryDate(rec: Partial<ApacLiabilityRoute>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<ApacLiabilityRoute>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacLiabilityRoute>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPerilCode(rec: Partial<ApacLiabilityRoute>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkContainerCount(rec: Partial<ApacLiabilityRoute>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

export function validateApacLiabilityRoute(rec: Partial<ApacLiabilityRoute>): string[] {
  const errors: string[] = [];
  checkRouteNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkSumInsured(rec, errors);
  checkUpdatedTs(rec, errors);
  checkExpiryDate(rec, errors);
  checkTaxAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPerilCode(rec, errors);
  checkContainerCount(rec, errors);
  return errors;
}

