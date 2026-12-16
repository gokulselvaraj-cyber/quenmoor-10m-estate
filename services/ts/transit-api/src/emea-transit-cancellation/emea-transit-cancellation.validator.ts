// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-cancellation - before it reaches the ledger

import { EmeaTransitCancellation } from './emea-transit-cancellation.model';

function checkCancellationNo(rec: Partial<EmeaTransitCancellation>, errors: string[]): void {
  const value = rec.cancellationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cancellation no is required');
  } else if (value.length > 12) {
    errors.push('cancellation no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitCancellation>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 10) {
    errors.push('transit ref must be at most 10 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaTransitCancellation>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaTransitCancellation>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaTransitCancellation>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaTransitCancellation>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaTransitCancellation>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaTransitCancellation>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<EmeaTransitCancellation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSurveyorRef(rec: Partial<EmeaTransitCancellation>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaTransitCancellation>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<EmeaTransitCancellation>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaTransitCancellation>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateEmeaTransitCancellation(rec: Partial<EmeaTransitCancellation>): string[] {
  const errors: string[] = [];
  checkCancellationNo(rec, errors);
  checkTransitRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkTaxAmount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkPerilCode(rec, errors);
  checkCountryCode(rec, errors);
  checkExpiryDate(rec, errors);
  checkLienFlag(rec, errors);
  checkSurveyorRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkNetAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

