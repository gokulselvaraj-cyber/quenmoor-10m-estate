// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateInlandCarrier(rec) {
  const errors = [];
  if (!rec.carrierNo || String(rec.carrierNo).trim() === '') errors.push('carrier no is required');
  if (!rec.inlandRef || String(rec.inlandRef).trim() === '') errors.push('inland ref is required');
  if (!(Number(rec.grossWeightKg) >= 0)) errors.push('gross weight kg must be zero or more');
  if (!(Number(rec.priority) >= 0)) errors.push('priority must be zero or more');
  if (!rec.voyageRef || String(rec.voyageRef).trim() === '') errors.push('voyage ref is required');
  if (!rec.contactEmail || String(rec.contactEmail).trim() === '') errors.push('contact email is required');
  if (!(Number(rec.containerCount) >= 0)) errors.push('container count must be zero or more');
  return errors;
}

export function isInlandCarrierWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandCarrierWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandCarrierWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandCarrierWithinLimit3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isInlandCarrierWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

