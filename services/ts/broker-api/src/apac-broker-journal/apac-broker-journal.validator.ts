// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-journal - for the nightly close

import { ApacBrokerJournal } from './apac-broker-journal.model';

function checkJournalNo(rec: Partial<ApacBrokerJournal>, errors: string[]): void {
  const value = rec.journalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('journal no is required');
  } else if (value.length > 12) {
    errors.push('journal no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<ApacBrokerJournal>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkCreatedTs(rec: Partial<ApacBrokerJournal>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<ApacBrokerJournal>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkInsuredName(rec: Partial<ApacBrokerJournal>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacBrokerJournal>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkLienFlag(rec: Partial<ApacBrokerJournal>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkSettlementDate(rec: Partial<ApacBrokerJournal>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkStatusCode(rec: Partial<ApacBrokerJournal>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkRatePct(rec: Partial<ApacBrokerJournal>, errors: string[]): void {
  const value = rec.ratePct;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('rate pct must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('rate pct is out of range');
  }
}

function checkEffectiveDate(rec: Partial<ApacBrokerJournal>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkCreatedBy(rec: Partial<ApacBrokerJournal>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacBrokerJournal>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacBrokerJournal>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateApacBrokerJournal(rec: Partial<ApacBrokerJournal>): string[] {
  const errors: string[] = [];
  checkJournalNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkCreatedTs(rec, errors);
  checkSurveyorRef(rec, errors);
  checkInsuredName(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkLienFlag(rec, errors);
  checkSettlementDate(rec, errors);
  checkStatusCode(rec, errors);
  checkRatePct(rec, errors);
  checkEffectiveDate(rec, errors);
  checkCreatedBy(rec, errors);
  checkTreatyRef(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

