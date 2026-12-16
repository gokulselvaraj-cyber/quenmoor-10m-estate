// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-referral - once the treaty year rolls over

import { EmeaProjectReferral } from './emea-project-referral.model';

function checkReferralNo(rec: Partial<EmeaProjectReferral>, errors: string[]): void {
  const value = rec.referralNo;
  if (value === undefined || value.trim() === '') {
    errors.push('referral no is required');
  } else if (value.length > 12) {
    errors.push('referral no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<EmeaProjectReferral>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 10) {
    errors.push('project ref must be at most 10 characters');
  }
}

function checkPortOfLoading(rec: Partial<EmeaProjectReferral>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkContactEmail(rec: Partial<EmeaProjectReferral>, errors: string[]): void {
  const value = rec.contactEmail;
  if (value === undefined || value.trim() === '') {
    errors.push('contact email is required');
  } else if (value.length > 80) {
    errors.push('contact email must be at most 80 characters');
  }
}

function checkPerilCode(rec: Partial<EmeaProjectReferral>, errors: string[]): void {
  const value = rec.perilCode;
  if (value === undefined || value.trim() === '') {
    errors.push('peril code is required');
  } else if (value.length > 4) {
    errors.push('peril code must be at most 4 characters');
  }
}

function checkSettlementDate(rec: Partial<EmeaProjectReferral>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkReserveAmount(rec: Partial<EmeaProjectReferral>, errors: string[]): void {
  const value = rec.reserveAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('reserve amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('reserve amount is out of range');
  }
}

function checkApprovedFlag(rec: Partial<EmeaProjectReferral>, errors: string[]): void {
  if (rec.approvedFlag === undefined) {
    rec.approvedFlag = false;
  }
}

function checkUpdatedTs(rec: Partial<EmeaProjectReferral>, errors: string[]): void {
  const value = rec.updatedTs;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('updated ts must be an ISO date');
  }
}

function checkVoyageRef(rec: Partial<EmeaProjectReferral>, errors: string[]): void {
  const value = rec.voyageRef;
  if (value === undefined || value.trim() === '') {
    errors.push('voyage ref is required');
  } else if (value.length > 16) {
    errors.push('voyage ref must be at most 16 characters');
  }
}

export function validateEmeaProjectReferral(rec: Partial<EmeaProjectReferral>): string[] {
  const errors: string[] = [];
  checkReferralNo(rec, errors);
  checkProjectRef(rec, errors);
  checkPortOfLoading(rec, errors);
  checkContactEmail(rec, errors);
  checkPerilCode(rec, errors);
  checkSettlementDate(rec, errors);
  checkReserveAmount(rec, errors);
  checkApprovedFlag(rec, errors);
  checkUpdatedTs(rec, errors);
  checkVoyageRef(rec, errors);
  return errors;
}

