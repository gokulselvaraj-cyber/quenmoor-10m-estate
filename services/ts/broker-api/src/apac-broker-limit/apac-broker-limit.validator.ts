// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-limit - once the treaty year rolls over

import { ApacBrokerLimit } from './apac-broker-limit.model';

function checkLimitNo(rec: Partial<ApacBrokerLimit>, errors: string[]): void {
  const value = rec.limitNo;
  if (value === undefined || value.trim() === '') {
    errors.push('limit no is required');
  } else if (value.length > 12) {
    errors.push('limit no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerLimit>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<ApacBrokerLimit>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkRemarks(rec: Partial<ApacBrokerLimit>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkRatePct(rec: Partial<ApacBrokerLimit>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkReserveAmount(rec: Partial<ApacBrokerLimit>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<ApacBrokerLimit>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkTreatyRef(rec: Partial<ApacBrokerLimit>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<ApacBrokerLimit>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkPortOfLoading(rec: Partial<ApacBrokerLimit>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkLienFlag(rec: Partial<ApacBrokerLimit>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkCountryCode(rec: Partial<ApacBrokerLimit>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkContainerCount(rec: Partial<ApacBrokerLimit>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

export function validateApacBrokerLimit(rec: Partial<ApacBrokerLimit>): string[] {
  const errors: string[] = [];
  checkLimitNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkRemarks(rec, errors);
  checkRatePct(rec, errors);
  checkReserveAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkTreatyRef(rec, errors);
  checkQuantity(rec, errors);
  checkPortOfLoading(rec, errors);
  checkLienFlag(rec, errors);
  checkCountryCode(rec, errors);
  checkContainerCount(rec, errors);
  return errors;
}

