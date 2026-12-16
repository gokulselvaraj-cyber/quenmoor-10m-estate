// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-exposure - after the broker amends the slip

import { BrokerExposure } from './broker-exposure.model';

function checkExposureNo(rec: Partial<BrokerExposure>, errors: string[]): void {
  const value = rec.exposureNo;
  if (value === undefined || value.trim() === '') {
    errors.push('exposure no is required');
  } else if (value.length > 12) {
    errors.push('exposure no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerExposure>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkRemarks(rec: Partial<BrokerExposure>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCancelledFlag(rec: Partial<BrokerExposure>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkSurveyorRef(rec: Partial<BrokerExposure>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkPortOfDischarge(rec: Partial<BrokerExposure>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCurrencyCode(rec: Partial<BrokerExposure>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkGrossWeightKg(rec: Partial<BrokerExposure>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkRatePct(rec: Partial<BrokerExposure>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkPerilCode(rec: Partial<BrokerExposure>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

export function validateBrokerExposure(rec: Partial<BrokerExposure>): string[] {
  const errors: string[] = [];
  checkExposureNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkRemarks(rec, errors);
  checkCancelledFlag(rec, errors);
  checkSurveyorRef(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCurrencyCode(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkRatePct(rec, errors);
  checkPerilCode(rec, errors);
  return errors;
}

