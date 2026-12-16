// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-recovery - when the vessel changes flag

import { MarineRecovery } from './marine-recovery.model';

function checkRecoveryNo(rec: Partial<MarineRecovery>, errors: string[]): void {
  const value = rec.recoveryNo;
  if (value === undefined || value.trim() === '') {
    errors.push('recovery no is required');
  } else if (value.length > 12) {
    errors.push('recovery no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<MarineRecovery>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkRemarks(rec: Partial<MarineRecovery>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkBrokerRef(rec: Partial<MarineRecovery>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkNetAmount(rec: Partial<MarineRecovery>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<MarineRecovery>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkCreatedBy(rec: Partial<MarineRecovery>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<MarineRecovery>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkContainerCount(rec: Partial<MarineRecovery>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkEffectiveDate(rec: Partial<MarineRecovery>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkPortOfLoading(rec: Partial<MarineRecovery>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkUpdatedTs(rec: Partial<MarineRecovery>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkSettlementDate(rec: Partial<MarineRecovery>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateMarineRecovery(rec: Partial<MarineRecovery>): string[] {
  const errors: string[] = [];
  checkRecoveryNo(rec, errors);
  checkMarineRef(rec, errors);
  checkRemarks(rec, errors);
  checkBrokerRef(rec, errors);
  checkNetAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkCreatedBy(rec, errors);
  checkVoyageRef(rec, errors);
  checkContainerCount(rec, errors);
  checkEffectiveDate(rec, errors);
  checkPortOfLoading(rec, errors);
  checkUpdatedTs(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

