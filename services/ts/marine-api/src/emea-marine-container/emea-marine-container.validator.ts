// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-container - before it reaches the ledger

import { EmeaMarineContainer } from './emea-marine-container.model';

function checkContainerNo(rec: Partial<EmeaMarineContainer>, errors: string[]): void {
  const value = rec.containerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('container no is required');
  } else if (value.length > 12) {
    errors.push('container no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineContainer>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkLineCount(rec: Partial<EmeaMarineContainer>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkPerilCode(rec: Partial<EmeaMarineContainer>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaMarineContainer>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkReserveAmount(rec: Partial<EmeaMarineContainer>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkPriority(rec: Partial<EmeaMarineContainer>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaMarineContainer>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaMarineContainer>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkVesselName(rec: Partial<EmeaMarineContainer>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaMarineContainer>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaMarineContainer>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

export function validateEmeaMarineContainer(rec: Partial<EmeaMarineContainer>): string[] {
  const errors: string[] = [];
  checkContainerNo(rec, errors);
  checkMarineRef(rec, errors);
  checkLineCount(rec, errors);
  checkPerilCode(rec, errors);
  checkEffectiveDate(rec, errors);
  checkReserveAmount(rec, errors);
  checkPriority(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkContactEmail(rec, errors);
  checkVesselName(rec, errors);
  checkBrokerRef(rec, errors);
  checkLienFlag(rec, errors);
  return errors;
}

