// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-route - so finance can reconcile

import { EmeaProjectRoute } from './emea-project-route.model';

function checkRouteNo(rec: Partial<EmeaProjectRoute>, errors: string[]): void {
  const value = rec.routeNo;
  if (value === undefined || value.trim() === '') {
    errors.push('route no is required');
  } else if (value.length > 12) {
    errors.push('route no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<EmeaProjectRoute>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 16) {
    errors.push('project ref must be at most 16 characters');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaProjectRoute>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCargoClass(rec: Partial<EmeaProjectRoute>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaProjectRoute>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<EmeaProjectRoute>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaProjectRoute>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaProjectRoute>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkSumInsured(rec: Partial<EmeaProjectRoute>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaProjectRoute>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaProjectRoute>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkRatePct(rec: Partial<EmeaProjectRoute>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaProjectRoute>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkPriority(rec: Partial<EmeaProjectRoute>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

export function validateEmeaProjectRoute(rec: Partial<EmeaProjectRoute>): string[] {
  const errors: string[] = [];
  checkRouteNo(rec, errors);
  checkProjectRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCargoClass(rec, errors);
  checkEffectiveDate(rec, errors);
  checkContactEmail(rec, errors);
  checkPortOfLoading(rec, errors);
  checkPerilCode(rec, errors);
  checkSumInsured(rec, errors);
  checkContainerCount(rec, errors);
  checkLienFlag(rec, errors);
  checkRatePct(rec, errors);
  checkInsuredName(rec, errors);
  checkPriority(rec, errors);
  return errors;
}

