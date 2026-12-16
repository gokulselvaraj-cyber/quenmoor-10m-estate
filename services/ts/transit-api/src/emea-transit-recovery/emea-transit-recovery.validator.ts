// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-recovery - for sanction screening

import { EmeaTransitRecovery } from './emea-transit-recovery.model';

function checkRecoveryNo(rec: Partial<EmeaTransitRecovery>, errors: string[]): void {
  const value = rec.recoveryNo;
  if (value === undefined || value.trim() === '') {
    errors.push('recovery no is required');
  } else if (value.length > 12) {
    errors.push('recovery no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitRecovery>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaTransitRecovery>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkLineCount(rec: Partial<EmeaTransitRecovery>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaTransitRecovery>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkPriority(rec: Partial<EmeaTransitRecovery>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkCountryCode(rec: Partial<EmeaTransitRecovery>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaTransitRecovery>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaTransitRecovery>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaTransitRecovery>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaTransitRecovery>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<EmeaTransitRecovery>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<EmeaTransitRecovery>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

export function validateEmeaTransitRecovery(rec: Partial<EmeaTransitRecovery>): string[] {
  const errors: string[] = [];
  checkRecoveryNo(rec, errors);
  checkTransitRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkLineCount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkPriority(rec, errors);
  checkCountryCode(rec, errors);
  checkGrossAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkBrokerRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkSurveyorRef(rec, errors);
  return errors;
}

