// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-adjuster - ahead of the audit cut-off

import { EmeaReinsuranceAdjuster } from './emea-reinsurance-adjuster.model';

function checkAdjusterNo(rec: Partial<EmeaReinsuranceAdjuster>, errors: string[]): void {
  const value = rec.adjusterNo;
  if (value === undefined || value.trim() === '') {
    errors.push('adjuster no is required');
  } else if (value.length > 12) {
    errors.push('adjuster no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<EmeaReinsuranceAdjuster>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<EmeaReinsuranceAdjuster>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaReinsuranceAdjuster>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkQuantity(rec: Partial<EmeaReinsuranceAdjuster>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkPriority(rec: Partial<EmeaReinsuranceAdjuster>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaReinsuranceAdjuster>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaReinsuranceAdjuster>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaReinsuranceAdjuster>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaReinsuranceAdjuster>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<EmeaReinsuranceAdjuster>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateEmeaReinsuranceAdjuster(rec: Partial<EmeaReinsuranceAdjuster>): string[] {
  const errors: string[] = [];
  checkAdjusterNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkRatePct(rec, errors);
  checkTaxAmount(rec, errors);
  checkQuantity(rec, errors);
  checkPriority(rec, errors);
  checkVoyageRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

