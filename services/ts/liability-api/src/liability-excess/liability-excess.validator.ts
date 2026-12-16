// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-excess - before it reaches the ledger

import { LiabilityExcess } from './liability-excess.model';

function checkExcessNo(rec: Partial<LiabilityExcess>, errors: string[]): void {
  const value = rec.excessNo;
  if (value === undefined || value.trim() === '') {
    errors.push('excess no is required');
  } else if (value.length > 12) {
    errors.push('excess no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityExcess>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkVoyageRef(rec: Partial<LiabilityExcess>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkSurveyorRef(rec: Partial<LiabilityExcess>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkStatusCode(rec: Partial<LiabilityExcess>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkQuantity(rec: Partial<LiabilityExcess>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkCreatedTs(rec: Partial<LiabilityExcess>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkGrossWeightKg(rec: Partial<LiabilityExcess>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkPriority(rec: Partial<LiabilityExcess>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkLienFlag(rec: Partial<LiabilityExcess>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkDeductibleAmount(rec: Partial<LiabilityExcess>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<LiabilityExcess>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkInsuredName(rec: Partial<LiabilityExcess>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkUpdatedTs(rec: Partial<LiabilityExcess>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateLiabilityExcess(rec: Partial<LiabilityExcess>): string[] {
  const errors: string[] = [];
  checkExcessNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkStatusCode(rec, errors);
  checkQuantity(rec, errors);
  checkCreatedTs(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkPriority(rec, errors);
  checkLienFlag(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkBrokerRef(rec, errors);
  checkInsuredName(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

