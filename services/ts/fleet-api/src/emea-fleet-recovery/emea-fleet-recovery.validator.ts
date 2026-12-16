// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-recovery - for the quarter-end accrual

import { EmeaFleetRecovery } from './emea-fleet-recovery.model';

function checkRecoveryNo(rec: Partial<EmeaFleetRecovery>, errors: string[]): void {
  const value = rec.recoveryNo;
  if (value === undefined || value.trim() === '') {
    errors.push('recovery no is required');
  } else if (value.length > 12) {
    errors.push('recovery no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetRecovery>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 12) {
    errors.push('fleet ref must be at most 12 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaFleetRecovery>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaFleetRecovery>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkQuantity(rec: Partial<EmeaFleetRecovery>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkCreatedTs(rec: Partial<EmeaFleetRecovery>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<EmeaFleetRecovery>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaFleetRecovery>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaFleetRecovery>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCountryCode(rec: Partial<EmeaFleetRecovery>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaFleetRecovery>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkNetAmount(rec: Partial<EmeaFleetRecovery>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

export function validateEmeaFleetRecovery(rec: Partial<EmeaFleetRecovery>): string[] {
  const errors: string[] = [];
  checkRecoveryNo(rec, errors);
  checkFleetRef(rec, errors);
  checkPerilCode(rec, errors);
  checkContainerCount(rec, errors);
  checkQuantity(rec, errors);
  checkCreatedTs(rec, errors);
  checkSurveyorRef(rec, errors);
  checkInsuredName(rec, errors);
  checkReserveAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkBrokerRef(rec, errors);
  checkNetAmount(rec, errors);
  return errors;
}

