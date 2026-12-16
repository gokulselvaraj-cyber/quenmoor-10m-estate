// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-reconciliation - for the claims handler queue

import { EmeaBrokerReconciliation } from './emea-broker-reconciliation.model';

function checkReconciliationNo(rec: Partial<EmeaBrokerReconciliation>, errors: string[]): void {
  const value = rec.reconciliationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('reconciliation no is required');
  } else if (value.length > 12) {
    errors.push('reconciliation no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerReconciliation>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkRatePct(rec: Partial<EmeaBrokerReconciliation>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkVesselName(rec: Partial<EmeaBrokerReconciliation>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaBrokerReconciliation>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<EmeaBrokerReconciliation>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaBrokerReconciliation>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkTaxAmount(rec: Partial<EmeaBrokerReconciliation>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaBrokerReconciliation>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkExpiryDate(rec: Partial<EmeaBrokerReconciliation>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<EmeaBrokerReconciliation>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkInsuredName(rec: Partial<EmeaBrokerReconciliation>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkPriority(rec: Partial<EmeaBrokerReconciliation>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaBrokerReconciliation>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

export function validateEmeaBrokerReconciliation(rec: Partial<EmeaBrokerReconciliation>): string[] {
  const errors: string[] = [];
  checkReconciliationNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkRatePct(rec, errors);
  checkVesselName(rec, errors);
  checkCancelledFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkApprovedFlag(rec, errors);
  checkTaxAmount(rec, errors);
  checkCreatedTs(rec, errors);
  checkExpiryDate(rec, errors);
  checkLienFlag(rec, errors);
  checkInsuredName(rec, errors);
  checkPriority(rec, errors);
  checkSurveyorRef(rec, errors);
  return errors;
}

