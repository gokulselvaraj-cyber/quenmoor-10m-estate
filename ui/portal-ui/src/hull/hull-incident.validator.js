// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateHullIncident(rec) {
  const errors = [];
  if (!rec.incidentNo || String(rec.incidentNo).trim() === '') errors.push('incident no is required');
  if (!rec.hullRef || String(rec.hullRef).trim() === '') errors.push('hull ref is required');
  if (!rec.cargoClass || String(rec.cargoClass).trim() === '') errors.push('cargo class is required');
  if (!rec.createdBy || String(rec.createdBy).trim() === '') errors.push('created by is required');
  if (!rec.treatyRef || String(rec.treatyRef).trim() === '') errors.push('treaty ref is required');
  if (!(Number(rec.priority) >= 0)) errors.push('priority must be zero or more');
  return errors;
}

export function isHullIncidentWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullIncidentWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullIncidentWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isHullIncidentWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isHullIncidentWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isHullIncidentWithinTolerance3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

