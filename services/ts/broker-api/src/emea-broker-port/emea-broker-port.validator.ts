// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-port - once the treaty year rolls over

import { EmeaBrokerPort } from './emea-broker-port.model';

function checkPortNo(rec: Partial<EmeaBrokerPort>, errors: string[]): void {
  const value = rec.portNo;
  if (value === undefined || value.trim() === '') {
    errors.push('port no is required');
  } else if (value.length > 12) {
    errors.push('port no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerPort>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaBrokerPort>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaBrokerPort>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkEffectiveDate(rec: Partial<EmeaBrokerPort>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkLineCount(rec: Partial<EmeaBrokerPort>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaBrokerPort>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPriority(rec: Partial<EmeaBrokerPort>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaBrokerPort>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCreatedBy(rec: Partial<EmeaBrokerPort>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaBrokerPort>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaBrokerPort>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaBrokerPort>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaBrokerPort(rec: Partial<EmeaBrokerPort>): string[] {
  const errors: string[] = [];
  checkPortNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkInsuredName(rec, errors);
  checkReserveAmount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkLineCount(rec, errors);
  checkCreatedTs(rec, errors);
  checkPriority(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCreatedBy(rec, errors);
  checkNetAmount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

