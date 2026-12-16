// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-voyage - for sanction screening

import { BrokerVoyage } from './broker-voyage.model';

function checkVoyageNo(rec: Partial<BrokerVoyage>, errors: string[]): void {
  const value = rec.voyageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage no is required');
  } else if (value.length > 12) {
    errors.push('voyage no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerVoyage>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkCancelledFlag(rec: Partial<BrokerVoyage>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkSettlementDate(rec: Partial<BrokerVoyage>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkGrossAmount(rec: Partial<BrokerVoyage>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<BrokerVoyage>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<BrokerVoyage>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkLineCount(rec: Partial<BrokerVoyage>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkContactEmail(rec: Partial<BrokerVoyage>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkTreatyRef(rec: Partial<BrokerVoyage>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

export function validateBrokerVoyage(rec: Partial<BrokerVoyage>): string[] {
  const errors: string[] = [];
  checkVoyageNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkSettlementDate(rec, errors);
  checkGrossAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkRemarks(rec, errors);
  checkLineCount(rec, errors);
  checkContactEmail(rec, errors);
  checkTreatyRef(rec, errors);
  return errors;
}

