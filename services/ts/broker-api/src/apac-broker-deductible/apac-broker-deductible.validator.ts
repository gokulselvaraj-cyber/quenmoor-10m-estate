// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-deductible - for the claims handler queue

import { ApacBrokerDeductible } from './apac-broker-deductible.model';

function checkDeductibleNo(rec: Partial<ApacBrokerDeductible>, errors: string[]): void {
  const value = rec.deductibleNo;
  if (value === undefined || value.trim() === '') {
    errors.push('deductible no is required');
  } else if (value.length > 12) {
    errors.push('deductible no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerDeductible>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacBrokerDeductible>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<ApacBrokerDeductible>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<ApacBrokerDeductible>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkSettlementDate(rec: Partial<ApacBrokerDeductible>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkReserveAmount(rec: Partial<ApacBrokerDeductible>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkSumInsured(rec: Partial<ApacBrokerDeductible>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('sum insured is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ApacBrokerDeductible>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<ApacBrokerDeductible>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<ApacBrokerDeductible>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkCargoClass(rec: Partial<ApacBrokerDeductible>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkLineCount(rec: Partial<ApacBrokerDeductible>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('line count is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<ApacBrokerDeductible>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

export function validateApacBrokerDeductible(rec: Partial<ApacBrokerDeductible>): string[] {
  const errors: string[] = [];
  checkDeductibleNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkLienFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkSettlementDate(rec, errors);
  checkReserveAmount(rec, errors);
  checkSumInsured(rec, errors);
  checkSurveyorRef(rec, errors);
  checkPriority(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkCargoClass(rec, errors);
  checkLineCount(rec, errors);
  checkGrossWeightKg(rec, errors);
  return errors;
}

