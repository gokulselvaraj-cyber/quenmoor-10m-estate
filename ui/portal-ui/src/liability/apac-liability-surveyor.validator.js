// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateApacLiabilitySurveyor(rec) {
  const errors = [];
  if (!rec.surveyorNo || String(rec.surveyorNo).trim() === '') errors.push('surveyor no is required');
  if (!rec.liabilityRef || String(rec.liabilityRef).trim() === '') errors.push('liability ref is required');
  if (!(Number(rec.priority) >= 0)) errors.push('priority must be zero or more');
  if (!(Number(rec.reserveAmount) >= 0)) errors.push('reserve amount must be zero or more');
  if (!rec.remarks || String(rec.remarks).trim() === '') errors.push('remarks is required');
  if (!rec.voyageRef || String(rec.voyageRef).trim() === '') errors.push('voyage ref is required');
  if (!rec.perilCode || String(rec.perilCode).trim() === '') errors.push('peril code is required');
  return errors;
}

export function isApacLiabilitySurveyorWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacLiabilitySurveyorWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacLiabilitySurveyorWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacLiabilitySurveyorWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacLiabilitySurveyorWithinTolerance3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacLiabilitySurveyorWithinTolerance4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacLiabilitySurveyorWithinTolerance5(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

