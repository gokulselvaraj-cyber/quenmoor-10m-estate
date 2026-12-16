// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-rate - for the claims handler queue

import { ApacProjectRate } from './apac-project-rate.model';

function checkRateNo(rec: Partial<ApacProjectRate>, errors: string[]): void {
  const value = rec.rateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('rate no is required');
  } else if (value.length > 12) {
    errors.push('rate no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ApacProjectRate>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 12) {
    errors.push('project ref must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacProjectRate>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacProjectRate>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkUpdatedTs(rec: Partial<ApacProjectRate>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkDeductibleAmount(rec: Partial<ApacProjectRate>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacProjectRate>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkLienFlag(rec: Partial<ApacProjectRate>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCancelledFlag(rec: Partial<ApacProjectRate>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkNetAmount(rec: Partial<ApacProjectRate>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkStatusCode(rec: Partial<ApacProjectRate>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkContainerCount(rec: Partial<ApacProjectRate>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

export function validateApacProjectRate(rec: Partial<ApacProjectRate>): string[] {
  const errors: string[] = [];
  checkRateNo(rec, errors);
  checkProjectRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkSettlementDate(rec, errors);
  checkUpdatedTs(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkContactEmail(rec, errors);
  checkLienFlag(rec, errors);
  checkCancelledFlag(rec, errors);
  checkNetAmount(rec, errors);
  checkStatusCode(rec, errors);
  checkContainerCount(rec, errors);
  return errors;
}

