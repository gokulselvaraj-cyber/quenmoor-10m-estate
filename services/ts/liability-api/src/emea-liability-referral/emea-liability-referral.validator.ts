// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-referral - for the nightly close

import { EmeaLiabilityReferral } from './emea-liability-referral.model';

function checkReferralNo(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  const value = rec.referralNo;
  if (value === undefined || value.trim() === '') {
    errors.push('referral no is required');
  } else if (value.length > 12) {
    errors.push('referral no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkReserveAmount(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkContainerCount(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkPortOfDischarge(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCancelledFlag(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkDeductibleAmount(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkUpdatedTs(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkLienFlag(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkEffectiveDate(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCreatedTs(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

export function validateEmeaLiabilityReferral(rec: Partial<EmeaLiabilityReferral>): string[] {
  const errors: string[] = [];
  checkReferralNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkInsuredName(rec, errors);
  checkReserveAmount(rec, errors);
  checkContainerCount(rec, errors);
  checkPortOfDischarge(rec, errors);
  checkSettlementDate(rec, errors);
  checkCancelledFlag(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkVoyageRef(rec, errors);
  checkUpdatedTs(rec, errors);
  checkLienFlag(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCreatedTs(rec, errors);
  return errors;
}

function checkLiabilityRef2(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 12) {
    errors.push('liability ref must be at most 12 characters');
  }
}

function checkInsuredName2(rec: Partial<EmeaLiabilityReferral>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

