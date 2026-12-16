// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateApacCargoLineslip(rec) {
  const errors = [];
  if (!rec.lineslipNo || String(rec.lineslipNo).trim() === '') errors.push('lineslip no is required');
  if (!rec.cargoRef || String(rec.cargoRef).trim() === '') errors.push('cargo ref is required');
  if (!(Number(rec.sumInsured) >= 0)) errors.push('sum insured must be zero or more');
  if (!rec.vesselName || String(rec.vesselName).trim() === '') errors.push('vessel name is required');
  if (!rec.voyageRef || String(rec.voyageRef).trim() === '') errors.push('voyage ref is required');
  if (!(Number(rec.ratePct) >= 0)) errors.push('rate pct must be zero or more');
  if (!(Number(rec.priority) >= 0)) errors.push('priority must be zero or more');
  if (!(Number(rec.taxAmount) >= 0)) errors.push('tax amount must be zero or more');
  return errors;
}

export function isApacCargoLineslipWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacCargoLineslipWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacCargoLineslipWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacCargoLineslipWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacCargoLineslipWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacCargoLineslipWithinTolerance3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacCargoLineslipWithinTolerance4(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

