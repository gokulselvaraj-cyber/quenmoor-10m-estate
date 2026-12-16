// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-carrier - so finance can reconcile

import { EmeaBrokerCarrier } from './emea-broker-carrier.model';

function checkCarrierNo(rec: Partial<EmeaBrokerCarrier>, errors: string[]): void {
  const value = rec.carrierNo;
  if (value === undefined || value.trim() === '') {
    errors.push('carrier no is required');
  } else if (value.length > 12) {
    errors.push('carrier no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<EmeaBrokerCarrier>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 16) {
    errors.push('broker ref must be at most 16 characters');
  }
}

function checkCountryCode(rec: Partial<EmeaBrokerCarrier>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaBrokerCarrier>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkTaxAmount(rec: Partial<EmeaBrokerCarrier>, errors: string[]): void {
  const value = rec.taxAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('tax amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('tax amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaBrokerCarrier>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkPortOfLoading(rec: Partial<EmeaBrokerCarrier>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaBrokerCarrier>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkGrossAmount(rec: Partial<EmeaBrokerCarrier>, errors: string[]): void {
  const value = rec.grossAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('gross amount must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('gross amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<EmeaBrokerCarrier>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkEffectiveDate(rec: Partial<EmeaBrokerCarrier>, errors: string[]): void {
  const value = rec.effectiveDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('effective date must be an ISO date');
  }
}

function checkInsuredName(rec: Partial<EmeaBrokerCarrier>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

export function validateEmeaBrokerCarrier(rec: Partial<EmeaBrokerCarrier>): string[] {
  const errors: string[] = [];
  checkCarrierNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkCountryCode(rec, errors);
  checkContactEmail(rec, errors);
  checkTaxAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkPortOfLoading(rec, errors);
  checkSettlementDate(rec, errors);
  checkGrossAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkEffectiveDate(rec, errors);
  checkInsuredName(rec, errors);
  return errors;
}

