// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-statement - for the quarter-end accrual

import { ApacBrokerStatement } from './apac-broker-statement.model';

function checkStatementNo(rec: Partial<ApacBrokerStatement>, errors: string[]): void {
  const value = rec.statementNo;
  if (value === undefined || value.trim() === '') {
    errors.push('statement no is required');
  } else if (value.length > 12) {
    errors.push('statement no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerStatement>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacBrokerStatement>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCountryCode(rec: Partial<ApacBrokerStatement>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkSumInsured(rec: Partial<ApacBrokerStatement>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkApprovedFlag(rec: Partial<ApacBrokerStatement>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkLienFlag(rec: Partial<ApacBrokerStatement>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkTaxAmount(rec: Partial<ApacBrokerStatement>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('tax amount is out of range');
  }
}

function checkContactEmail(rec: Partial<ApacBrokerStatement>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkCancelledFlag(rec: Partial<ApacBrokerStatement>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<ApacBrokerStatement>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkPortOfDischarge(rec: Partial<ApacBrokerStatement>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

export function validateApacBrokerStatement(rec: Partial<ApacBrokerStatement>): string[] {
  const errors: string[] = [];
  checkStatementNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkCountryCode(rec, errors);
  checkSumInsured(rec, errors);
  checkApprovedFlag(rec, errors);
  checkLienFlag(rec, errors);
  checkTaxAmount(rec, errors);
  checkContactEmail(rec, errors);
  checkCancelledFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkPortOfDischarge(rec, errors);
  return errors;
}

