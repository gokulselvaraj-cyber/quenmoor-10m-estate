// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-retrocession - for the quarter-end accrual

import { EmeaFleetRetrocession } from './emea-fleet-retrocession.model';

function checkRetrocessionNo(rec: Partial<EmeaFleetRetrocession>, errors: string[]): void {
  const value = rec.retrocessionNo;
  if (value === undefined || value.trim() === '') {
    errors.push('retrocession no is required');
  } else if (value.length > 12) {
    errors.push('retrocession no must be at most 12 characters');
  }
}

function checkFleetRef(rec: Partial<EmeaFleetRetrocession>, errors: string[]): void {
  const value = rec.fleetRef;
  if (value === undefined || value.trim() === '') {
    errors.push('fleet ref is required');
  } else if (value.length > 10) {
    errors.push('fleet ref must be at most 10 characters');
  }
}

function checkApprovedFlag(rec: Partial<EmeaFleetRetrocession>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkReserveAmount(rec: Partial<EmeaFleetRetrocession>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkPortOfLoading(rec: Partial<EmeaFleetRetrocession>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaFleetRetrocession>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaFleetRetrocession>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaFleetRetrocession>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaFleetRetrocession>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<EmeaFleetRetrocession>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

export function validateEmeaFleetRetrocession(rec: Partial<EmeaFleetRetrocession>): string[] {
  const errors: string[] = [];
  checkRetrocessionNo(rec, errors);
  checkFleetRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkPortOfLoading(rec, errors);
  checkInsuredName(rec, errors);
  checkContactEmail(rec, errors);
  checkBrokerRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCargoClass(rec, errors);
  return errors;
}

