// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-document - for the claims handler queue

import { EmeaBrokerDocument } from './emea-broker-document.model';

function checkDocumentNo(rec: Partial<EmeaBrokerDocument>, errors: string[]): void {
  const value = rec.documentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('document no is required');
  } else if (value.length > 12) {
    errors.push('document no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerDocument>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaBrokerDocument>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaBrokerDocument>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkGrossAmount(rec: Partial<EmeaBrokerDocument>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaBrokerDocument>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkGrossWeightKg(rec: Partial<EmeaBrokerDocument>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<EmeaBrokerDocument>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkRatePct(rec: Partial<EmeaBrokerDocument>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkPriority(rec: Partial<EmeaBrokerDocument>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('priority is out of range');
  }
}

export function validateEmeaBrokerDocument(rec: Partial<EmeaBrokerDocument>): string[] {
  const errors: string[] = [];
  checkDocumentNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkGrossAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkRatePct(rec, errors);
  checkPriority(rec, errors);
  return errors;
}

