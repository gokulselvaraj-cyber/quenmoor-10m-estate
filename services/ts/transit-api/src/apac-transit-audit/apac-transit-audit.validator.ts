// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-audit - after the broker amends the slip

import { ApacTransitAudit } from './apac-transit-audit.model';

function checkAuditNo(rec: Partial<ApacTransitAudit>, errors: string[]): void {
  const value = rec.auditNo;
  if (value === undefined || value.trim() === '') {
    errors.push('audit no is required');
  } else if (value.length > 12) {
    errors.push('audit no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<ApacTransitAudit>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 12) {
    errors.push('transit ref must be at most 12 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacTransitAudit>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacTransitAudit>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCancelledFlag(rec: Partial<ApacTransitAudit>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCreatedTs(rec: Partial<ApacTransitAudit>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<ApacTransitAudit>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacTransitAudit>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkSettlementDate(rec: Partial<ApacTransitAudit>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkUpdatedTs(rec: Partial<ApacTransitAudit>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkRemarks(rec: Partial<ApacTransitAudit>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkStatusCode(rec: Partial<ApacTransitAudit>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkSumInsured(rec: Partial<ApacTransitAudit>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

export function validateApacTransitAudit(rec: Partial<ApacTransitAudit>): string[] {
  const errors: string[] = [];
  checkAuditNo(rec, errors);
  checkTransitRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCreatedTs(rec, errors);
  checkPortOfLoading(rec, errors);
  checkBrokerRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkUpdatedTs(rec, errors);
  checkRemarks(rec, errors);
  checkStatusCode(rec, errors);
  checkSumInsured(rec, errors);
  return errors;
}

