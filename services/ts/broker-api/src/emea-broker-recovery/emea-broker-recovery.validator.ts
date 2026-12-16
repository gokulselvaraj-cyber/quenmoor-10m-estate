// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-recovery - when the vessel changes flag

import { EmeaBrokerRecovery } from './emea-broker-recovery.model';

function checkRecoveryNo(rec: Partial<EmeaBrokerRecovery>, errors: string[]): void {
  const value = rec.recoveryNo;
  if (value === undefined || value.trim() === '') {
    errors.push('recovery no is required');
  } else if (value.length > 12) {
    errors.push('recovery no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerRecovery>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkGrossAmount(rec: Partial<EmeaBrokerRecovery>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkCargoClass(rec: Partial<EmeaBrokerRecovery>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaBrokerRecovery>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaBrokerRecovery>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkRemarks(rec: Partial<EmeaBrokerRecovery>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCancelledFlag(rec: Partial<EmeaBrokerRecovery>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<EmeaBrokerRecovery>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<EmeaBrokerRecovery>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaBrokerRecovery>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaBrokerRecovery>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateEmeaBrokerRecovery(rec: Partial<EmeaBrokerRecovery>): string[] {
  const errors: string[] = [];
  checkRecoveryNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkGrossAmount(rec, errors);
  checkCargoClass(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkVoyageRef(rec, errors);
  checkRemarks(rec, errors);
  checkCancelledFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPerilCode(rec, errors);
  checkCurrencyCode(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

