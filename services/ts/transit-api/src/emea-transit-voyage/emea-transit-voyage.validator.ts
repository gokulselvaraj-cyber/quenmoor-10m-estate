// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-voyage - when the vessel changes flag

import { EmeaTransitVoyage } from './emea-transit-voyage.model';

function checkVoyageNo(rec: Partial<EmeaTransitVoyage>, errors: string[]): void {
  const value = rec.voyageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage no is required');
  } else if (value.length > 12) {
    errors.push('voyage no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitVoyage>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkInsuredName(rec: Partial<EmeaTransitVoyage>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkRatePct(rec: Partial<EmeaTransitVoyage>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('rate pct is out of range');
  }
}

function checkVoyageRef(rec: Partial<EmeaTransitVoyage>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkQuantity(rec: Partial<EmeaTransitVoyage>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('quantity is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaTransitVoyage>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaTransitVoyage>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkNetAmount(rec: Partial<EmeaTransitVoyage>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('net amount is out of range');
  }
}

function checkStatusCode(rec: Partial<EmeaTransitVoyage>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaTransitVoyage>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkContainerCount(rec: Partial<EmeaTransitVoyage>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaTransitVoyage>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

export function validateEmeaTransitVoyage(rec: Partial<EmeaTransitVoyage>): string[] {
  const errors: string[] = [];
  checkVoyageNo(rec, errors);
  checkTransitRef(rec, errors);
  checkInsuredName(rec, errors);
  checkRatePct(rec, errors);
  checkVoyageRef(rec, errors);
  checkQuantity(rec, errors);
  checkTaxAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkNetAmount(rec, errors);
  checkStatusCode(rec, errors);
  checkCurrencyCode(rec, errors);
  checkContainerCount(rec, errors);
  checkSurveyorRef(rec, errors);
  return errors;
}

