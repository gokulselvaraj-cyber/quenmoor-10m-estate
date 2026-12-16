// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-voyage - when the vessel changes flag

import { TransitVoyage } from './transit-voyage.model';

function checkVoyageNo(rec: Partial<TransitVoyage>, errors: string[]): void {
  const value = rec.voyageNo;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage no is required');
  } else if (value.length > 12) {
    errors.push('voyage no must be at most 12 characters');
  }
}

function checkTransitRef(rec: Partial<TransitVoyage>, errors: string[]): void {
  const value = rec.transitRef;
  if (value === undefined || value.trim() === '') {
    errors.push('transit ref is required');
  } else if (value.length > 16) {
    errors.push('transit ref must be at most 16 characters');
  }
}

function checkApprovedFlag(rec: Partial<TransitVoyage>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkContactEmail(rec: Partial<TransitVoyage>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPortOfLoading(rec: Partial<TransitVoyage>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCountryCode(rec: Partial<TransitVoyage>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkInsuredName(rec: Partial<TransitVoyage>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkLienFlag(rec: Partial<TransitVoyage>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkLineCount(rec: Partial<TransitVoyage>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('line count is out of range');
  }
}

function checkSurveyorRef(rec: Partial<TransitVoyage>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<TransitVoyage>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

export function validateTransitVoyage(rec: Partial<TransitVoyage>): string[] {
  const errors: string[] = [];
  checkVoyageNo(rec, errors);
  checkTransitRef(rec, errors);
  checkApprovedFlag(rec, errors);
  checkContactEmail(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCountryCode(rec, errors);
  checkInsuredName(rec, errors);
  checkLienFlag(rec, errors);
  checkLineCount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkSettlementDate(rec, errors);
  return errors;
}

function checkInsuredName2(rec: Partial<TransitVoyage>, errors: string[]): void {
  const value = rec.insuredName;
  if (value === undefined || value.trim() === '') {
    errors.push('insured name is required');
  } else if (value.length > 60) {
    errors.push('insured name must be at most 60 characters');
  }
}

function checkLineCount2(rec: Partial<TransitVoyage>, errors: string[]): void {
  const value = rec.lineCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('line count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('line count is out of range');
  }
}

function checkLienFlag2(rec: Partial<TransitVoyage>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

