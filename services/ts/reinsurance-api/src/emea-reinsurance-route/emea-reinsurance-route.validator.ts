// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-route - for the claims handler queue

import { EmeaReinsuranceRoute } from './emea-reinsurance-route.model';

function checkRouteNo(rec: Partial<EmeaReinsuranceRoute>, errors: string[]): void {
  const value = rec.routeNo;
  if (value === undefined || value.trim() === '') {
    errors.push('route no is required');
  } else if (value.length > 12) {
    errors.push('route no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceRoute>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaReinsuranceRoute>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkTaxAmount(rec: Partial<EmeaReinsuranceRoute>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaReinsuranceRoute>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkCreatedBy(rec: Partial<EmeaReinsuranceRoute>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaReinsuranceRoute>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<EmeaReinsuranceRoute>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<EmeaReinsuranceRoute>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaReinsuranceRoute>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaReinsuranceRoute>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaReinsuranceRoute>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkContactEmail(rec: Partial<EmeaReinsuranceRoute>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaReinsuranceRoute>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateEmeaReinsuranceRoute(rec: Partial<EmeaReinsuranceRoute>): string[] {
  const errors: string[] = [];
  checkRouteNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkTaxAmount(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkCreatedBy(rec, errors);
  checkEffectiveDate(rec, errors);
  checkSurveyorRef(rec, errors);
  checkRatePct(rec, errors);
  checkStatusCode(rec, errors);
  checkContainerCount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

