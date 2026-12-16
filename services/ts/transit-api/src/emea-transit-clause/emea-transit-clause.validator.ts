// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-clause - for the claims handler queue

import { EmeaTransitClause } from './emea-transit-clause.model';

function checkClauseNo(rec: Partial<EmeaTransitClause>, errors: string[]): void {
  const value = rec.clauseNo;
  if (value === undefined || value.trim() === '') {
    errors.push('clause no is required');
  } else if (value.length > 12) {
    errors.push('clause no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<EmeaTransitClause>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaTransitClause>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkCurrencyCode(rec: Partial<EmeaTransitClause>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkRemarks(rec: Partial<EmeaTransitClause>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaTransitClause>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaTransitClause>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<EmeaTransitClause>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaTransitClause>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('tax amount is out of range');
  }
}

function checkLienFlag(rec: Partial<EmeaTransitClause>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkBrokerRef(rec: Partial<EmeaTransitClause>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 14) {
    errors.push('broker ref must be at most 14 characters');
  }
}

export function validateEmeaTransitClause(rec: Partial<EmeaTransitClause>): string[] {
  const errors: string[] = [];
  checkClauseNo(rec, errors);
  checkTransitRef(rec, errors);
  checkPerilCode(rec, errors);
  checkCurrencyCode(rec, errors);
  checkRemarks(rec, errors);
  checkPortOfLoading(rec, errors);
  checkEffectiveDate(rec, errors);
  checkVoyageRef(rec, errors);
  checkTaxAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkBrokerRef(rec, errors);
  return errors;
}

function checkTransitRef2(rec: Partial<EmeaTransitClause>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

