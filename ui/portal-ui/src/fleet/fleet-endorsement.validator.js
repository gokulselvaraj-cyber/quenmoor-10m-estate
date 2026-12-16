// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateFleetEndorsement(rec) {
  const errors = [];
  if (!rec.endorsementNo || String(rec.endorsementNo).trim() === '') errors.push('endorsement no is required');
  if (!rec.fleetRef || String(rec.fleetRef).trim() === '') errors.push('fleet ref is required');
  if (!rec.surveyorRef || String(rec.surveyorRef).trim() === '') errors.push('surveyor ref is required');
  if (!rec.cargoClass || String(rec.cargoClass).trim() === '') errors.push('cargo class is required');
  if (!(Number(rec.priority) >= 0)) errors.push('priority must be zero or more');
  if (!(Number(rec.taxAmount) >= 0)) errors.push('tax amount must be zero or more');
  if (!rec.countryCode || String(rec.countryCode).trim() === '') errors.push('country code is required');
  if (!(Number(rec.ratePct) >= 0)) errors.push('rate pct must be zero or more');
  return errors;
}

export function isFleetEndorsementWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetEndorsementWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetEndorsementWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetEndorsementWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetEndorsementWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetEndorsementWithinAppetite3(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

