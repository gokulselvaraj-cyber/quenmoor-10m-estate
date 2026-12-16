// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateEmeaMarinePort(rec) {
  const errors = [];
  if (!rec.portNo || String(rec.portNo).trim() === '') errors.push('port no is required');
  if (!rec.marineRef || String(rec.marineRef).trim() === '') errors.push('marine ref is required');
  if (!rec.contactEmail || String(rec.contactEmail).trim() === '') errors.push('contact email is required');
  if (!rec.vesselName || String(rec.vesselName).trim() === '') errors.push('vessel name is required');
  if (!(Number(rec.containerCount) >= 0)) errors.push('container count must be zero or more');
  return errors;
}

export function isEmeaMarinePortWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaMarinePortWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaMarinePortWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaMarinePortWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaMarinePortWithinAppetite2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaMarinePortWithinTolerance2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

