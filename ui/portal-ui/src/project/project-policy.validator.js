// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateProjectPolicy(rec) {
  const errors = [];
  if (!rec.policyNo || String(rec.policyNo).trim() === '') errors.push('policy no is required');
  if (!rec.projectRef || String(rec.projectRef).trim() === '') errors.push('project ref is required');
  if (!rec.insuredName || String(rec.insuredName).trim() === '') errors.push('insured name is required');
  if (!rec.portOfLoading || String(rec.portOfLoading).trim() === '') errors.push('port of loading is required');
  if (!(Number(rec.quantity) >= 0)) errors.push('quantity must be zero or more');
  if (!(Number(rec.ratePct) >= 0)) errors.push('rate pct must be zero or more');
  return errors;
}

export function isProjectPolicyWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectPolicyWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectPolicyWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectPolicyWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

