// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-inspection - for the claims handler queue

import { ProjectInspection } from './project-inspection.model';

function checkInspectionNo(rec: Partial<ProjectInspection>, errors: string[]): void {
  const value = rec.inspectionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('inspection no is required');
  } else if (value.length > 12) {
    errors.push('inspection no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ProjectInspection>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 12) {
    errors.push('project ref must be at most 12 characters');
  }
}

function checkPortOfLoading(rec: Partial<ProjectInspection>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkStatusCode(rec: Partial<ProjectInspection>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCancelledFlag(rec: Partial<ProjectInspection>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkExpiryDate(rec: Partial<ProjectInspection>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<ProjectInspection>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkApprovedFlag(rec: Partial<ProjectInspection>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkSumInsured(rec: Partial<ProjectInspection>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkCountryCode(rec: Partial<ProjectInspection>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkBrokerRef(rec: Partial<ProjectInspection>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkPriority(rec: Partial<ProjectInspection>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkEffectiveDate(rec: Partial<ProjectInspection>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

export function validateProjectInspection(rec: Partial<ProjectInspection>): string[] {
  const errors: string[] = [];
  checkInspectionNo(rec, errors);
  checkProjectRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkStatusCode(rec, errors);
  checkCancelledFlag(rec, errors);
  checkExpiryDate(rec, errors);
  checkLienFlag(rec, errors);
  checkApprovedFlag(rec, errors);
  checkSumInsured(rec, errors);
  checkCountryCode(rec, errors);
  checkBrokerRef(rec, errors);
  checkPriority(rec, errors);
  checkEffectiveDate(rec, errors);
  return errors;
}

