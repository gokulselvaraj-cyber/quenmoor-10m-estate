// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-excess - for the nightly close

import { ApacBrokerExcess } from './apac-broker-excess.model';

function checkExcessNo(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  const value = rec.excessNo;
  if (value === undefined || value.trim() === '') {
    errors.push('excess no is required');
  } else if (value.length > 12) {
    errors.push('excess no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkCreatedBy(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkVesselName(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkContainerCount(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkStatusCode(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkRemarks(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkReserveAmount(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkPerilCode(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkUpdatedTs(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkExpiryDate(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkApprovedFlag(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateApacBrokerExcess(rec: Partial<ApacBrokerExcess>): string[] {
  const errors: string[] = [];
  checkExcessNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkCreatedBy(rec, errors);
  checkVesselName(rec, errors);
  checkContainerCount(rec, errors);
  checkCancelledFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkRemarks(rec, errors);
  checkReserveAmount(rec, errors);
  checkPerilCode(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkUpdatedTs(rec, errors);
  checkExpiryDate(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

function checkBrokerRef2(rec: Partial<ApacBrokerExcess>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

