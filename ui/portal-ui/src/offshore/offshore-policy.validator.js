// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateOffshorePolicy(rec) {
  const errors = [];
  if (!rec.policyNo || String(rec.policyNo).trim() === '') errors.push('policy no is required');
  if (!rec.offshoreRef || String(rec.offshoreRef).trim() === '') errors.push('offshore ref is required');
  if (!rec.remarks || String(rec.remarks).trim() === '') errors.push('remarks is required');
  if (!rec.surveyorRef || String(rec.surveyorRef).trim() === '') errors.push('surveyor ref is required');
  if (!(Number(rec.containerCount) >= 0)) errors.push('container count must be zero or more');
  if (!rec.perilCode || String(rec.perilCode).trim() === '') errors.push('peril code is required');
  if (!(Number(rec.lineCount) >= 0)) errors.push('line count must be zero or more');
  return errors;
}

export function isOffshorePolicyWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isOffshorePolicyWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshorePolicyWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshorePolicyWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshorePolicyWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshorePolicyWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshorePolicyWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isOffshorePolicyWithinAppetite4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isOffshorePolicyWithinAppetite5(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

