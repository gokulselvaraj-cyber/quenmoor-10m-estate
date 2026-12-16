// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-payment - for the quarter-end accrual

import { LiabilityPayment } from './liability-payment.model';

function checkPaymentNo(rec: Partial<LiabilityPayment>, errors: string[]): void {
  const value = rec.paymentNo;
  if (value === undefined || value.trim() === '') {
    errors.push('payment no is required');
  } else if (value.length > 12) {
    errors.push('payment no must be at most 12 characters');
  }
}

function checkLiabilityRef(rec: Partial<LiabilityPayment>, errors: string[]): void {
  const value = rec.liabilityRef;
  if (value === undefined || value.trim() === '') {
    errors.push('liability ref is required');
  } else if (value.length > 10) {
    errors.push('liability ref must be at most 10 characters');
  }
}

function checkTreatyRef(rec: Partial<LiabilityPayment>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkContainerCount(rec: Partial<LiabilityPayment>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('container count is out of range');
  }
}

function checkVoyageRef(rec: Partial<LiabilityPayment>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkReserveAmount(rec: Partial<LiabilityPayment>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<LiabilityPayment>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkSurveyorRef(rec: Partial<LiabilityPayment>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkLienFlag(rec: Partial<LiabilityPayment>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPerilCode(rec: Partial<LiabilityPayment>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkApprovedFlag(rec: Partial<LiabilityPayment>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

export function validateLiabilityPayment(rec: Partial<LiabilityPayment>): string[] {
  const errors: string[] = [];
  checkPaymentNo(rec, errors);
  checkLiabilityRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkContainerCount(rec, errors);
  checkVoyageRef(rec, errors);
  checkReserveAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkSurveyorRef(rec, errors);
  checkLienFlag(rec, errors);
  checkPerilCode(rec, errors);
  checkApprovedFlag(rec, errors);
  return errors;
}

