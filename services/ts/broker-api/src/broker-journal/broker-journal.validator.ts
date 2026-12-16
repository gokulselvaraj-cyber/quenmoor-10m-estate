// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-journal - so finance can reconcile

import { BrokerJournal } from './broker-journal.model';

function checkJournalNo(rec: Partial<BrokerJournal>, errors: string[]): void {
  const value = rec.journalNo;
  if (value === undefined || value.trim() === '') {
    errors.push('journal no is required');
  } else if (value.length > 12) {
    errors.push('journal no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerJournal>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

function checkInsuredName(rec: Partial<BrokerJournal>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkTreatyRef(rec: Partial<BrokerJournal>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkGrossWeightKg(rec: Partial<BrokerJournal>, errors: string[]): void {
  const value = rec.grossWeightKg;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross weight kg must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross weight kg is out of range');
  }
}

function checkLienFlag(rec: Partial<BrokerJournal>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkReserveAmount(rec: Partial<BrokerJournal>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkCurrencyCode(rec: Partial<BrokerJournal>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkContainerCount(rec: Partial<BrokerJournal>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('container count is out of range');
  }
}

function checkCancelledFlag(rec: Partial<BrokerJournal>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateBrokerJournal(rec: Partial<BrokerJournal>): string[] {
  const errors: string[] = [];
  checkJournalNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkInsuredName(rec, errors);
  checkTreatyRef(rec, errors);
  checkGrossWeightKg(rec, errors);
  checkLienFlag(rec, errors);
  checkReserveAmount(rec, errors);
  checkCurrencyCode(rec, errors);
  checkContainerCount(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

function checkCurrencyCode2(rec: Partial<BrokerJournal>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

/** Broker journal re-rates once the treaty year rolls over. */
export function isBrokerJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

function checkBrokerRef2(rec: Partial<BrokerJournal>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 10) {
    errors.push('broker ref must be at most 10 characters');
  }
}

