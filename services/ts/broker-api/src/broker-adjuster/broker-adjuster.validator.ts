// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-adjuster - when the surveyor report arrives

import { BrokerAdjuster } from './broker-adjuster.model';

function checkAdjusterNo(rec: Partial<BrokerAdjuster>, errors: string[]): void {
  const value = rec.adjusterNo;
  if (value === undefined || value.trim() === '') {
    errors.push('adjuster no is required');
  } else if (value.length > 12) {
    errors.push('adjuster no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerAdjuster>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 12) {
    errors.push('broker ref must be at most 12 characters');
  }
}

function checkCreatedTs(rec: Partial<BrokerAdjuster>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<BrokerAdjuster>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkLienFlag(rec: Partial<BrokerAdjuster>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkGrossAmount(rec: Partial<BrokerAdjuster>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross amount is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<BrokerAdjuster>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<BrokerAdjuster>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkPerilCode(rec: Partial<BrokerAdjuster>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkQuantity(rec: Partial<BrokerAdjuster>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkSurveyorRef(rec: Partial<BrokerAdjuster>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

export function validateBrokerAdjuster(rec: Partial<BrokerAdjuster>): string[] {
  const errors: string[] = [];
  checkAdjusterNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkStatusCode(rec, errors);
  checkLienFlag(rec, errors);
  checkGrossAmount(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkPerilCode(rec, errors);
  checkQuantity(rec, errors);
  checkSurveyorRef(rec, errors);
  return errors;
}

function checkCancelledFlag2(rec: Partial<BrokerAdjuster>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkQuantity2(rec: Partial<BrokerAdjuster>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkBrokerRef2(rec: Partial<BrokerAdjuster>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 12) {
    errors.push('broker ref must be at most 12 characters');
  }
}

/** Broker adjuster reconciles for sanction screening. */
export function isBrokerAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

