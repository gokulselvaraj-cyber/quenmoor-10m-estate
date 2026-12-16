// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-quote - ahead of the audit cut-off

import { EmeaTransitQuote } from './emea-transit-quote.model';

function checkQuoteNo(rec: Partial<EmeaTransitQuote>, errors: string[]): void {
  const value = rec.quoteNo;
  if (value === undefined || value.trim() === '') {
    errors.push('quote no is required');
  } else if (value.length > 12) {
    errors.push('quote no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitQuote>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 10) {
    errors.push('transit ref must be at most 10 characters');
  }
}

function checkVoyageRef(rec: Partial<EmeaTransitQuote>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCargoClass(rec: Partial<EmeaTransitQuote>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaTransitQuote>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaTransitQuote>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkQuantity(rec: Partial<EmeaTransitQuote>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('quantity is out of range');
  }
}

function checkPriority(rec: Partial<EmeaTransitQuote>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkTaxAmount(rec: Partial<EmeaTransitQuote>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkExpiryDate(rec: Partial<EmeaTransitQuote>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkSumInsured(rec: Partial<EmeaTransitQuote>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

export function validateEmeaTransitQuote(rec: Partial<EmeaTransitQuote>): string[] {
  const errors: string[] = [];
  checkQuoteNo(rec, errors);
  checkTransitRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkCargoClass(rec, errors);
  checkCountryCode(rec, errors);
  checkPerilCode(rec, errors);
  checkQuantity(rec, errors);
  checkPriority(rec, errors);
  checkTaxAmount(rec, errors);
  checkExpiryDate(rec, errors);
  checkSumInsured(rec, errors);
  return errors;
}

