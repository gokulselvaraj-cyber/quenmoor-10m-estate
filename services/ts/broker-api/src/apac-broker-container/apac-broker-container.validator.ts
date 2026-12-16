// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-container - when the vessel changes flag

import { ApacBrokerContainer } from './apac-broker-container.model';

function checkContainerNo(rec: Partial<ApacBrokerContainer>, errors: string[]): void {
  const value = rec.containerNo;
  if (value === undefined || value.trim() === '') {
    errors.push('container no is required');
  } else if (value.length > 12) {
    errors.push('container no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerContainer>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacBrokerContainer>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkRatePct(rec: Partial<ApacBrokerContainer>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('rate pct is out of range');
  }
}

function checkPriority(rec: Partial<ApacBrokerContainer>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('priority is out of range');
  }
}

function checkGrossAmount(rec: Partial<ApacBrokerContainer>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkSettlementDate(rec: Partial<ApacBrokerContainer>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkEffectiveDate(rec: Partial<ApacBrokerContainer>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkQuantity(rec: Partial<ApacBrokerContainer>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkCancelledFlag(rec: Partial<ApacBrokerContainer>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkTreatyRef(rec: Partial<ApacBrokerContainer>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<ApacBrokerContainer>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

export function validateApacBrokerContainer(rec: Partial<ApacBrokerContainer>): string[] {
  const errors: string[] = [];
  checkContainerNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkRatePct(rec, errors);
  checkPriority(rec, errors);
  checkGrossAmount(rec, errors);
  checkSettlementDate(rec, errors);
  checkEffectiveDate(rec, errors);
  checkQuantity(rec, errors);
  checkCancelledFlag(rec, errors);
  checkTreatyRef(rec, errors);
  checkContactEmail(rec, errors);
  return errors;
}

function checkCancelledFlag2(rec: Partial<ApacBrokerContainer>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkContactEmail2(rec: Partial<ApacBrokerContainer>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

