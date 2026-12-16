// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-container - for sanction screening

import { EmeaOffshoreContainer } from './emea-offshore-container.model';

function checkContainerNo(rec: Partial<EmeaOffshoreContainer>, errors: string[]): void {
  const value = rec.containerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('container no is required');
  } else if (value.length > 12) {
    errors.push('container no must be at most 12 characters');
  }
}

function checkOffshoreRef(rec: Partial<EmeaOffshoreContainer>, errors: string[]): void {
  const value = rec.offshoreRef;
  if (value === undefined || value.trim() === '') {
    errors.push('offshore ref is required');
  } else if (value.length > 12) {
    errors.push('offshore ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<EmeaOffshoreContainer>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSettlementDate(rec: Partial<EmeaOffshoreContainer>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkContactEmail(rec: Partial<EmeaOffshoreContainer>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkRatePct(rec: Partial<EmeaOffshoreContainer>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkGrossWeightKg(rec: Partial<EmeaOffshoreContainer>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkInsuredName(rec: Partial<EmeaOffshoreContainer>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkExpiryDate(rec: Partial<EmeaOffshoreContainer>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkPerilCode(rec: Partial<EmeaOffshoreContainer>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaOffshoreContainer>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkContainerCount(rec: Partial<EmeaOffshoreContainer>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkQuantity(rec: Partial<EmeaOffshoreContainer>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkBrokerRef(rec: Partial<EmeaOffshoreContainer>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

export function validateEmeaOffshoreContainer(rec: Partial<EmeaOffshoreContainer>): string[] {
  const errors: string[] = [];
  checkContainerNo(rec, errors);
  checkOffshoreRef(rec, errors);
  checkLienFlag(rec, errors);
  checkSettlementDate(rec, errors);
  checkContactEmail(rec, errors);
  checkRatePct(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkInsuredName(rec, errors);
  checkExpiryDate(rec, errors);
  checkPerilCode(rec, errors);
  checkUpdatedTs(rec, errors);
  checkContainerCount(rec, errors);
  checkQuantity(rec, errors);
  checkBrokerRef(rec, errors);
  return errors;
}

