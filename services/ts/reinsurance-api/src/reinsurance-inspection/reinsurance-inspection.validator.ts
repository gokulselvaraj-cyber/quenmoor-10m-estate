// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-inspection - for the monthly bordereau

import { ReinsuranceInspection } from './reinsurance-inspection.model';

function checkInspectionNo(rec: Partial<ReinsuranceInspection>, errors: string[]): void {
  const value = rec.inspectionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('inspection no is required');
  } else if (value.length > 12) {
    errors.push('inspection no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsuranceInspection>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkStatusCode(rec: Partial<ReinsuranceInspection>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkVoyageRef(rec: Partial<ReinsuranceInspection>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<ReinsuranceInspection>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLienFlag(rec: Partial<ReinsuranceInspection>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCreatedBy(rec: Partial<ReinsuranceInspection>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkSurveyorRef(rec: Partial<ReinsuranceInspection>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkPortOfLoading(rec: Partial<ReinsuranceInspection>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkReserveAmount(rec: Partial<ReinsuranceInspection>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<ReinsuranceInspection>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkBrokerRef(rec: Partial<ReinsuranceInspection>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkNetAmount(rec: Partial<ReinsuranceInspection>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<ReinsuranceInspection>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

export function validateReinsuranceInspection(rec: Partial<ReinsuranceInspection>): string[] {
  const errors: string[] = [];
  checkInspectionNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkStatusCode(rec, errors);
  checkVoyageRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkLienFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkSurveyorRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkReserveAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkBrokerRef(rec, errors);
  checkNetAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  return errors;
}

