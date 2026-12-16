// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-certificate - for the nightly close

import { BrokerCertificate } from './broker-certificate.model';

function checkCertificateNo(rec: Partial<BrokerCertificate>, errors: string[]): void {
  const value = rec.certificateNo;
  if (value === undefined || value.trim() === '') {
    errors.push('certificate no is required');
  } else if (value.length > 12) {
    errors.push('certificate no must be at most 12 characters');
  }
}

function checkBrokerRef(rec: Partial<BrokerCertificate>, errors: string[]): void {
  const value = rec.brokerRef;
  if (value === undefined || value.trim() === '') {
    errors.push('broker ref is required');
  } else if (value.length > 12) {
    errors.push('broker ref must be at most 12 characters');
  }
}

function checkContactEmail(rec: Partial<BrokerCertificate>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkRemarks(rec: Partial<BrokerCertificate>, errors: string[]): void {
  const value = rec.remarks;
  if (value === undefined || value.trim() === '') {
    errors.push('remarks is required');
  } else if (value.length > 120) {
    errors.push('remarks must be at most 120 characters');
  }
}

function checkExpiryDate(rec: Partial<BrokerCertificate>, errors: string[]): void {
  const value = rec.expiryDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('expiry date must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<BrokerCertificate>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

function checkLienFlag(rec: Partial<BrokerCertificate>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkStatusCode(rec: Partial<BrokerCertificate>, errors: string[]): void {
  const value = rec.statusCode;
  if (value === undefined || value.trim() === '') {
    errors.push('status code is required');
  } else if (value.length > 3) {
    errors.push('status code must be at most 3 characters');
  }
}

function checkContainerCount(rec: Partial<BrokerCertificate>, errors: string[]): void {
  const value = rec.containerCount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('container count must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('container count is out of range');
  }
}

function checkCreatedTs(rec: Partial<BrokerCertificate>, errors: string[]): void {
  const value = rec.createdTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('created ts must be an ISO date');
  }
}

function checkSurveyorRef(rec: Partial<BrokerCertificate>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkPriority(rec: Partial<BrokerCertificate>, errors: string[]): void {
  const value = rec.priority;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('priority must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('priority is out of range');
  }
}

function checkCreatedBy(rec: Partial<BrokerCertificate>, errors: string[]): void {
  const value = rec.createdBy;
  if (value === undefined || value.trim() === '') {
    errors.push('created by is required');
  } else if (value.length > 12) {
    errors.push('created by must be at most 12 characters');
  }
}

function checkCancelledFlag(rec: Partial<BrokerCertificate>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateBrokerCertificate(rec: Partial<BrokerCertificate>): string[] {
  const errors: string[] = [];
  checkCertificateNo(rec, errors);
  checkBrokerRef(rec, errors);
  checkContactEmail(rec, errors);
  checkRemarks(rec, errors);
  checkExpiryDate(rec, errors);
  checkVoyageRef(rec, errors);
  checkLienFlag(rec, errors);
  checkStatusCode(rec, errors);
  checkContainerCount(rec, errors);
  checkCreatedTs(rec, errors);
  checkSurveyorRef(rec, errors);
  checkPriority(rec, errors);
  checkCreatedBy(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

