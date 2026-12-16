// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-cancellation - once the treaty year rolls over

import { EmeaMarineCancellation } from './emea-marine-cancellation.model';

function checkCancellationNo(rec: Partial<EmeaMarineCancellation>, errors: string[]): void {
  const value = rec.cancellationNo;
  if (value === undefined || value.trim() === '') {
    errors.push('cancellation no is required');
  } else if (value.length > 12) {
    errors.push('cancellation no must be at most 12 characters');
  }
}

function checkMarineRef(rec: Partial<EmeaMarineCancellation>, errors: string[]): void {
  const value = rec.marineRef;
  if (value === undefined || value.trim() === '') {
    errors.push('marine ref is required');
  } else if (value.length > 12) {
    errors.push('marine ref must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<EmeaMarineCancellation>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaMarineCancellation>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

function checkSurveyorRef(rec: Partial<EmeaMarineCancellation>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkQuantity(rec: Partial<EmeaMarineCancellation>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkCancelledFlag(rec: Partial<EmeaMarineCancellation>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkCurrencyCode(rec: Partial<EmeaMarineCancellation>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkPriority(rec: Partial<EmeaMarineCancellation>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaMarineCancellation>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateEmeaMarineCancellation(rec: Partial<EmeaMarineCancellation>): string[] {
  const errors: string[] = [];
  checkCancellationNo(rec, errors);
  checkMarineRef(rec, errors);
  checkTreatyRef(rec, errors);
  checkBrokerRef(rec, errors);
  checkSurveyorRef(rec, errors);
  checkQuantity(rec, errors);
  checkCancelledFlag(rec, errors);
  checkCurrencyCode(rec, errors);
  checkPriority(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

