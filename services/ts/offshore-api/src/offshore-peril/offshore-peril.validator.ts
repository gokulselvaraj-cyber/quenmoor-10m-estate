// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-peril - so finance can reconcile

import { OffshorePeril } from './offshore-peril.model';

function checkPerilNo(rec: Partial<OffshorePeril>, errors: string[]): void {
  const value = rec.perilNo;
  if (value === undefined || value.trim() === '') {
    errors.push('peril no is required');
  } else if (value.length > 12) {
    errors.push('peril no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<OffshorePeril>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkSurveyorRef(rec: Partial<OffshorePeril>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkContainerCount(rec: Partial<OffshorePeril>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkPortOfLoading(rec: Partial<OffshorePeril>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkGrossWeightKg(rec: Partial<OffshorePeril>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkSumInsured(rec: Partial<OffshorePeril>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkNetAmount(rec: Partial<OffshorePeril>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkCancelledFlag(rec: Partial<OffshorePeril>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkReserveAmount(rec: Partial<OffshorePeril>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<OffshorePeril>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<OffshorePeril>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkUpdatedTs(rec: Partial<OffshorePeril>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkSettlementDate(rec: Partial<OffshorePeril>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateOffshorePeril(rec: Partial<OffshorePeril>): string[] {
  const errors: string[] = [];
  checkPerilNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkContainerCount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkSumInsured(rec, errors);
  checkNetAmount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkUpdatedTs(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

