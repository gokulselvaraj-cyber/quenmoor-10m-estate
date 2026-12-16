// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-deductible - when the surveyor report arrives

import { ApacLiabilityDeductible } from './apac-liability-deductible.model';

function checkDeductibleNo(rec: Partial<ApacLiabilityDeductible>, errors: string[]): void {
  const value = rec.deductibleNo;
  if (value === undefined || value.trim() === '') {
    errors.push('deductible no is required');
  } else if (value.length > 12) {
    errors.push('deductible no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<ApacLiabilityDeductible>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkEffectiveDate(rec: Partial<ApacLiabilityDeductible>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<ApacLiabilityDeductible>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkReserveAmount(rec: Partial<ApacLiabilityDeductible>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacLiabilityDeductible>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkVesselName(rec: Partial<ApacLiabilityDeductible>, errors: string[]): void {
  const value = rec.vesselName;
  if (value === undefined || value.trim() === '') {
    errors.push('vessel name is required');
  } else if (value.length > 40) {
    errors.push('vessel name must be at most 40 characters');
  }
}

function checkPortOfDischarge(rec: Partial<ApacLiabilityDeductible>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkQuantity(rec: Partial<ApacLiabilityDeductible>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkDeductibleAmount(rec: Partial<ApacLiabilityDeductible>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkBrokerRef(rec: Partial<ApacLiabilityDeductible>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacLiabilityDeductible>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkRatePct(rec: Partial<ApacLiabilityDeductible>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

export function validateApacLiabilityDeductible(rec: Partial<ApacLiabilityDeductible>): string[] {
  const errors: string[] = [];
  checkDeductibleNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCancelledFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkVesselName(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkQuantity(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkBrokerRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkRatePct(rec, errors);
  return errors;
}

