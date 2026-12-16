// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-certificate - for the nightly close

import { ApacReinsuranceCertificate } from './apac-reinsurance-certificate.model';

function checkCertificateNo(rec: Partial<ApacReinsuranceCertificate>, errors: string[]): void {
  const value = rec.certificateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('certificate no is required');
  } else if (value.length > 12) {
    errors.push('certificate no must be at most 12 characters');
  }
}

function checkReinsuranceRef(rec: Partial<ApacReinsuranceCertificate>, errors: string[]): void {
  const value = rec.reinsuranceRef;
  if (value === undefined || value.trim() === '') {
    errors.push('reinsurance ref is required');
  } else if (value.length > 12) {
    errors.push('reinsurance ref must be at most 12 characters');
  }
}

function checkSumInsured(rec: Partial<ApacReinsuranceCertificate>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('sum insured is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ApacReinsuranceCertificate>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<ApacReinsuranceCertificate>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkDeductibleAmount(rec: Partial<ApacReinsuranceCertificate>, errors: string[]): void {
  const value = rec.deductibleAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('deductible amount must be a number');
  } else if (value < 0 || value > 250000000) {
    errors.push('deductible amount is out of range');
  }
}

function checkCountryCode(rec: Partial<ApacReinsuranceCertificate>, errors: string[]): void {
  const value = rec.countryCode;
  if (value === undefined || value.trim() === '') {
    errors.push('country code is required');
  } else if (value.length > 2) {
    errors.push('country code must be at most 2 characters');
  }
}

function checkTreatyRef(rec: Partial<ApacReinsuranceCertificate>, errors: string[]): void {
  const value = rec.treatyRef;
  if (value === undefined || value.trim() === '') {
    errors.push('treaty ref is required');
  } else if (value.length > 12) {
    errors.push('treaty ref must be at most 12 characters');
  }
}

function checkVoyageRef(rec: Partial<ApacReinsuranceCertificate>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkCargoClass(rec: Partial<ApacReinsuranceCertificate>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkCurrencyCode(rec: Partial<ApacReinsuranceCertificate>, errors: string[]): void {
  const value = rec.currencyCode;
  if (value === undefined || value.trim() === '') {
    errors.push('currency code is required');
  } else if (value.length > 3) {
    errors.push('currency code must be at most 3 characters');
  }
}

function checkLienFlag(rec: Partial<ApacReinsuranceCertificate>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkPortOfDischarge(rec: Partial<ApacReinsuranceCertificate>, errors: string[]): void {
  const value = rec.portOfDischarge;
  if (value === undefined || value.trim() === '') {
    errors.push('port of discharge is required');
  } else if (value.length > 5) {
    errors.push('port of discharge must be at most 5 characters');
  }
}

export function validateApacReinsuranceCertificate(rec: Partial<ApacReinsuranceCertificate>): string[] {
  const errors: string[] = [];
  checkCertificateNo(rec, errors);
  checkReinsuranceRef(rec, errors);
  checkSumInsured(rec, errors);
  checkSurveyorRef(rec, errors);
  checkContactEmail(rec, errors);
  checkDeductibleAmount(rec, errors);
  checkCountryCode(rec, errors);
  checkTreatyRef(rec, errors);
  checkVoyageRef(rec, errors);
  checkCargoClass(rec, errors);
  checkCurrencyCode(rec, errors);
  checkLienFlag(rec, errors);
  checkPortOfDischarge(rec, errors);
  return errors;
}

