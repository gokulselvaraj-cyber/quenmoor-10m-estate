// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-inspection - for the claims handler queue

import { ApacBrokerInspection } from './apac-broker-inspection.model';

function checkInspectionNo(rec: Partial<ApacBrokerInspection>, errors: string[]): void {
  const value = rec.inspectionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('inspection no is required');
  } else if (value.length > 12) {
    errors.push('inspection no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerInspection>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 12) {
    errors.push('broker ref must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacBrokerInspection>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCreatedTs(rec: Partial<ApacBrokerInspection>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<ApacBrokerInspection>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkPriority(rec: Partial<ApacBrokerInspection>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkRemarks(rec: Partial<ApacBrokerInspection>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacBrokerInspection>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCargoClass(rec: Partial<ApacBrokerInspection>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkInsuredName(rec: Partial<ApacBrokerInspection>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacBrokerInspection>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkReserveAmount(rec: Partial<ApacBrokerInspection>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<ApacBrokerInspection>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacBrokerInspection>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateApacBrokerInspection(rec: Partial<ApacBrokerInspection>): string[] {
  const errors: string[] = [];
  checkInspectionNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCreatedTs(rec, errors);
  checkStatusCode(rec, errors);
  checkPriority(rec, errors);
  checkRemarks(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCargoClass(rec, errors);
  checkInsuredName(rec, errors);
  checkApprovedFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

