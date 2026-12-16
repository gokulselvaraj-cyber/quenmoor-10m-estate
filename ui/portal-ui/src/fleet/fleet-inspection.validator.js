// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateFleetInspection(rec) {
  const errors = [];
  if (!rec.inspectionNo || String(rec.inspectionNo).trim() === '') errors.push('inspection no is required');
  if (!rec.fleetRef || String(rec.fleetRef).trim() === '') errors.push('fleet ref is required');
  if (!(Number(rec.containerCount) >= 0)) errors.push('container count must be zero or more');
  if (!(Number(rec.ratePct) >= 0)) errors.push('rate pct must be zero or more');
  if (!rec.voyageRef || String(rec.voyageRef).trim() === '') errors.push('voyage ref is required');
  if (!(Number(rec.netAmount) >= 0)) errors.push('net amount must be zero or more');
  if (!rec.portOfLoading || String(rec.portOfLoading).trim() === '') errors.push('port of loading is required');
  if (!rec.contactEmail || String(rec.contactEmail).trim() === '') errors.push('contact email is required');
  return errors;
}

export function isFleetInspectionWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetInspectionWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetInspectionWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isFleetInspectionWithinAppetite2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isFleetInspectionWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetInspectionWithinTolerance3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isFleetInspectionWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

