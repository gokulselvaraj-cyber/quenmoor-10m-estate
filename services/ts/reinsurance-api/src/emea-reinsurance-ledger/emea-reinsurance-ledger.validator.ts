// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-ledger - for the quarter-end accrual

import { EmeaReinsuranceLedger } from './emea-reinsurance-ledger.model';

function checkLedgerNo(rec: Partial<EmeaReinsuranceLedger>, errors: string[]): void {
  const value = rec.ledgerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('ledger no is required');
  } else if (value.length > 12) {
    errors.push('ledger no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceLedger>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 10) {
    errors.push('reinsurance ref must be at most 10 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaReinsuranceLedger>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkTreatyRef(rec: Partial<EmeaReinsuranceLedger>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaReinsuranceLedger>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaReinsuranceLedger>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<EmeaReinsuranceLedger>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<EmeaReinsuranceLedger>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaReinsuranceLedger>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaReinsuranceLedger>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkBrokerRef(rec: Partial<EmeaReinsuranceLedger>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkQuantity(rec: Partial<EmeaReinsuranceLedger>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

export function validateEmeaReinsuranceLedger(rec: Partial<EmeaReinsuranceLedger>): string[] {
  const errors: string[] = [];
  checkLedgerNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkLienFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCreatedTs(rec, errors);
  checkPortOfLoading(rec, errors);
  checkNetAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkBrokerRef(rec, errors);
  checkQuantity(rec, errors);
  return errors;
}

