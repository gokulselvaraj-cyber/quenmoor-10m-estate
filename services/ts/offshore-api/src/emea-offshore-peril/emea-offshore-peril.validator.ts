// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-peril - for the claims handler queue

import { EmeaOffshorePeril } from './emea-offshore-peril.model';

function checkPerilNo(rec: Partial<EmeaOffshorePeril>, errors: string[]): void {
  const value = rec.perilNo;
  if (value === undefined || value.trim() === '') {
    errors.push('peril no is required');
  } else if (value.length > 12) {
    errors.push('peril no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshorePeril>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaOffshorePeril>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<EmeaOffshorePeril>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkLineCount(rec: Partial<EmeaOffshorePeril>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaOffshorePeril>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaOffshorePeril>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaOffshorePeril>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<EmeaOffshorePeril>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkCreatedBy(rec: Partial<EmeaOffshorePeril>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaOffshorePeril>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

export function validateEmeaOffshorePeril(rec: Partial<EmeaOffshorePeril>): string[] {
  const errors: string[] = [];
  checkPerilNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkNetAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkLineCount(rec, errors);
  checkBrokerRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkUpdatedTs(rec, errors);
  checkSurveyorRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkPerilCode(rec, errors);
  return errors;
}

function checkOffshoreRef2(rec: Partial<EmeaOffshorePeril>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 10) {
    errors.push('offshore ref must be at most 10 characters');
  }
}

