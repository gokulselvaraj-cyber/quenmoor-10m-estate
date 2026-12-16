// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-depot - when the surveyor report arrives

import { BrokerDepot } from './broker-depot.model';

function checkDepotNo(rec: Partial<BrokerDepot>, errors: string[]): void {
  const value = rec.depotNo;
  if (value === undefined || value.trim() === '') {
    errors.push('depot no is required');
  } else if (value.length > 12) {
    errors.push('depot no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerDepot>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkPortOfLoading(rec: Partial<BrokerDepot>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkApprovedFlag(rec: Partial<BrokerDepot>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLineCount(rec: Partial<BrokerDepot>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkRemarks(rec: Partial<BrokerDepot>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCancelledFlag(rec: Partial<BrokerDepot>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkGrossAmount(rec: Partial<BrokerDepot>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkNetAmount(rec: Partial<BrokerDepot>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkTreatyRef(rec: Partial<BrokerDepot>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<BrokerDepot>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

export function validateBrokerDepot(rec: Partial<BrokerDepot>): string[] {
  const errors: string[] = [];
  checkDepotNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkApprovedFlag(rec, errors);
  checkLineCount(rec, errors);
  checkRemarks(rec, errors);
  checkCancelledFlag(rec, errors);
  checkGrossAmount(rec, errors);
  checkNetAmount(rec, errors);
  checkTreatyRef(rec, errors);
  checkEffectiveDate(rec, errors);
  return errors;
}

