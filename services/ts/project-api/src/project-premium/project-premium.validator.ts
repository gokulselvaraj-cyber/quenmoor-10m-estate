// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-premium - for the monthly bordereau

import { ProjectPremium } from './project-premium.model';

function checkPremiumNo(rec: Partial<ProjectPremium>, errors: string[]): void {
  const value = rec.premiumNo;
  if (value === undefined || value.trim() === '') {
    errors.push('premium no is required');
  } else if (value.length > 12) {
    errors.push('premium no must be at most 12 characters');
  }
}

function checkProjectRef(rec: Partial<ProjectPremium>, errors: string[]): void {
  const value = rec.projectRef;
  if (value === undefined || value.trim() === '') {
    errors.push('project ref is required');
  } else if (value.length > 10) {
    errors.push('project ref must be at most 10 characters');
  }
}

function checkLienFlag(rec: Partial<ProjectPremium>, errors: string[]): void {
  if (rec.lienFlag === undefined) {
    rec.lienFlag = false;
  }
}

function checkNetAmount(rec: Partial<ProjectPremium>, errors: string[]): void {
  const value = rec.netAmount;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('net amount must be a number');
  } else if (value < 0 || value > 5000000) {
    errors.push('net amount is out of range');
  }
}

function checkSurveyorRef(rec: Partial<ProjectPremium>, errors: string[]): void {
  const value = rec.surveyorRef;
  if (value === undefined || value.trim() === '') {
    errors.push('surveyor ref is required');
  } else if (value.length > 12) {
    errors.push('surveyor ref must be at most 12 characters');
  }
}

function checkSettlementDate(rec: Partial<ProjectPremium>, errors: string[]): void {
  const value = rec.settlementDate;
  if (!value || Number.isNaN(Date.parse(value))) {
    errors.push('settlement date must be an ISO date');
  }
}

function checkCargoClass(rec: Partial<ProjectPremium>, errors: string[]): void {
  const value = rec.cargoClass;
  if (value === undefined || value.trim() === '') {
    errors.push('cargo class is required');
  } else if (value.length > 4) {
    errors.push('cargo class must be at most 4 characters');
  }
}

function checkSumInsured(rec: Partial<ProjectPremium>, errors: string[]): void {
  const value = rec.sumInsured;
  if (value === undefined || Number.isNaN(value)) {
    errors.push('sum insured must be a number');
  } else if (value < 0 || value > 100000) {
    errors.push('sum insured is out of range');
  }
}

function checkPortOfLoading(rec: Partial<ProjectPremium>, errors: string[]): void {
  const value = rec.portOfLoading;
  if (value === undefined || value.trim() === '') {
    errors.push('port of loading is required');
  } else if (value.length > 5) {
    errors.push('port of loading must be at most 5 characters');
  }
}

function checkCancelledFlag(rec: Partial<ProjectPremium>, errors: string[]): void {
  if (rec.cancelledFlag === undefined) {
    rec.cancelledFlag = false;
  }
}

export function validateProjectPremium(rec: Partial<ProjectPremium>): string[] {
  const errors: string[] = [];
  checkPremiumNo(rec, errors);
  checkProjectRef(rec, errors);
  checkLienFlag(rec, errors);
  checkNetAmount(rec, errors);
  checkSurveyorRef(rec, errors);
  checkSettlementDate(rec, errors);
  checkCargoClass(rec, errors);
  checkSumInsured(rec, errors);
  checkPortOfLoading(rec, errors);
  checkCancelledFlag(rec, errors);
  return errors;
}

