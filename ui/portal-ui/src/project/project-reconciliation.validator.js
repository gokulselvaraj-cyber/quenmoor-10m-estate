// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateProjectReconciliation(rec) {
  const errors = [];
  if (!rec.reconciliationNo || String(rec.reconciliationNo).trim() === '') errors.push('reconciliation no is required');
  if (!rec.projectRef || String(rec.projectRef).trim() === '') errors.push('project ref is required');
  if (!rec.statusCode || String(rec.statusCode).trim() === '') errors.push('status code is required');
  if (!(Number(rec.containerCount) >= 0)) errors.push('container count must be zero or more');
  if (!(Number(rec.deductibleAmount) >= 0)) errors.push('deductible amount must be zero or more');
  if (!rec.voyageRef || String(rec.voyageRef).trim() === '') errors.push('voyage ref is required');
  if (!rec.remarks || String(rec.remarks).trim() === '') errors.push('remarks is required');
  return errors;
}

export function isProjectReconciliationWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectReconciliationWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectReconciliationWithinLimit2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectReconciliationWithinLimit3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectReconciliationWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectReconciliationWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectReconciliationWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isProjectReconciliationWithinLimit4(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isProjectReconciliationWithinAppetite4(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isProjectReconciliationWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

