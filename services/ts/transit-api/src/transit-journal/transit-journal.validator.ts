// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-journal - for the quarter-end accrual

import { TransitJournal } from './transit-journal.model';

function checkJournalNo(rec: Partial<TransitJournal>, errors: string[]): void {
  const value = rec.journalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('journal no is required');
  } else if (value.length > 12) {
    errors.push('journal no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<TransitJournal>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 10) {
    errors.push('transit ref must be at most 10 characters');
  }
}

function checkSettlementDate(rec: Partial<TransitJournal>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkInsuredName(rec: Partial<TransitJournal>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkRemarks(rec: Partial<TransitJournal>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkCreatedTs(rec: Partial<TransitJournal>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkNetAmount(rec: Partial<TransitJournal>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('net amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<TransitJournal>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkDeductibleAmount(rec: Partial<TransitJournal>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('deductible amount is out of range');
  }
}

function checkQuantity(rec: Partial<TransitJournal>, errors: string[]): void {
  const value = rec.quantity;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('quantity must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('quantity is out of range');
  }
}

function checkPortOfLoading(rec: Partial<TransitJournal>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

export function validateTransitJournal(rec: Partial<TransitJournal>): string[] {
  const errors: string[] = [];
  checkJournalNo(rec, errors);
  checkTransitRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkInsuredName(rec, errors);
  checkRemarks(rec, errors);
  checkCreatedTs(rec, errors);
  checkNetAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkQuantity(rec, errors);
  checkPortOfLoading(rec, errors);
  return errors;
}

