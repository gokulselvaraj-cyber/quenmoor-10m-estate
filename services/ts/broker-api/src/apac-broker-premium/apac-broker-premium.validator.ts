// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-premium - once the treaty year rolls over

import { ApacBrokerPremium } from './apac-broker-premium.model';

function checkPremiumNo(rec: Partial<ApacBrokerPremium>, errors: string[]): void {
  const value = rec.premiumNo;
  if (value === undefined || value.trim() === '') {
    errors.push('premium no is required');
  } else if (value.length > 12) {
    errors.push('premium no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerPremium>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 12) {
    errors.push('broker ref must be at most 12 characters');
  }
}

function checkGrossWeightKg(rec: Partial<ApacBrokerPremium>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkQuantity(rec: Partial<ApacBrokerPremium>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkCreatedBy(rec: Partial<ApacBrokerPremium>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<ApacBrokerPremium>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkCreatedTs(rec: Partial<ApacBrokerPremium>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<ApacBrokerPremium>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCancelledFlag(rec: Partial<ApacBrokerPremium>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCountryCode(rec: Partial<ApacBrokerPremium>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkPriority(rec: Partial<ApacBrokerPremium>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ApacBrokerPremium>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacBrokerPremium>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateApacBrokerPremium(rec: Partial<ApacBrokerPremium>): string[] {
  const errors: string[] = [];
  checkPremiumNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkQuantity(rec, errors);
  checkCreatedBy(rec, errors);
  checkLineCount(rec, errors);
  checkCreatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCountryCode(rec, errors);
  checkPriority(rec, errors);
  checkSurveyorRef(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

