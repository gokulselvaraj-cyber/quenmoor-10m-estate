// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateCargoPeril(rec) {
  const errors = [];
  if (!rec.perilNo || String(rec.perilNo).trim() === '') errors.push('peril no is required');
  if (!rec.cargoRef || String(rec.cargoRef).trim() === '') errors.push('cargo ref is required');
  if (!rec.insuredName || String(rec.insuredName).trim() === '') errors.push('insured name is required');
  if (!rec.portOfLoading || String(rec.portOfLoading).trim() === '') errors.push('port of loading is required');
  if (!rec.statusCode || String(rec.statusCode).trim() === '') errors.push('status code is required');
  if (!(Number(rec.grossWeightKg) >= 0)) errors.push('gross weight kg must be zero or more');
  if (!(Number(rec.lineCount) >= 0)) errors.push('line count must be zero or more');
  if (!rec.voyageRef || String(rec.voyageRef).trim() === '') errors.push('voyage ref is required');
  return errors;
}

export function isCargoPerilWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoPerilWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoPerilWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoPerilWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isCargoPerilWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isCargoPerilWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

