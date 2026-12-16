// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-condition - for the claims handler queue

import { ReinsuranceCondition } from './reinsurance-condition.model';

function checkConditionNo(rec: Partial<ReinsuranceCondition>, errors: string[]): void {
  const value = rec.conditionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('condition no is required');
  } else if (value.length > 12) {
    errors.push('condition no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ReinsuranceCondition>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 10) {
    errors.push('reinsurance ref must be at most 10 characters');
  }
}

function checkPortOfLoading(rec: Partial<ReinsuranceCondition>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCreatedBy(rec: Partial<ReinsuranceCondition>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<ReinsuranceCondition>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkContainerCount(rec: Partial<ReinsuranceCondition>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkLienFlag(rec: Partial<ReinsuranceCondition>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<ReinsuranceCondition>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkInsuredName(rec: Partial<ReinsuranceCondition>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkQuantity(rec: Partial<ReinsuranceCondition>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkBrokerRef(rec: Partial<ReinsuranceCondition>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkVesselName(rec: Partial<ReinsuranceCondition>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ReinsuranceCondition>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkUpdatedTs(rec: Partial<ReinsuranceCondition>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

export function validateReinsuranceCondition(rec: Partial<ReinsuranceCondition>): string[] {
  const errors: string[] = [];
  checkConditionNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCreatedBy(rec, errors);
  checkCancelledFlag(rec, errors);
  checkContainerCount(rec, errors);
  checkLienFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkInsuredName(rec, errors);
  checkQuantity(rec, errors);
  checkBrokerRef(rec, errors);
  checkVesselName(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkUpdatedTs(rec, errors);
  return errors;
}

