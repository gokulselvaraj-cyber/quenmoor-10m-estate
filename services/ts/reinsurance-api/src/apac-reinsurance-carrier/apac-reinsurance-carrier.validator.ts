// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-carrier - ahead of the audit cut-off

import { ApacReinsuranceCarrier } from './apac-reinsurance-carrier.model';

function checkCarrierNo(rec: Partial<ApacReinsuranceCarrier>, errors: string[]): void {
  const value = rec.carrierNo;
  if (value === undefined || value.trim() === '') {
    errors.push('carrier no is required');
  } else if (value.length > 12) {
    errors.push('carrier no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceCarrier>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 16) {
    errors.push('reinsurance ref must be at most 16 characters');
  }
}

function checkRemarks(rec: Partial<ApacReinsuranceCarrier>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacReinsuranceCarrier>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkStatusCode(rec: Partial<ApacReinsuranceCarrier>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkPerilCode(rec: Partial<ApacReinsuranceCarrier>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkPortOfLoading(rec: Partial<ApacReinsuranceCarrier>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkSurveyorRef(rec: Partial<ApacReinsuranceCarrier>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacReinsuranceCarrier>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkInsuredName(rec: Partial<ApacReinsuranceCarrier>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateApacReinsuranceCarrier(rec: Partial<ApacReinsuranceCarrier>): string[] {
  const errors: string[] = [];
  checkCarrierNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkRemarks(rec, errors);
  checkApprovedFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkPerilCode(rec, errors);
  checkPortOfLoading(rec, errors);
  checkSurveyorRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

