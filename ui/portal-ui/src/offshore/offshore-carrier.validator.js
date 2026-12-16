// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateOffshoreCarrier(rec) {
  const errors = [];
  if (!rec.carrierNo || String(rec.carrierNo).trim() === '') errors.push('carrier no is required');
  if (!rec.offshoreRef || String(rec.offshoreRef).trim() === '') errors.push('offshore ref is required');
  if (!(Number(rec.netAmount) >= 0)) errors.push('net amount must be zero or more');
  if (!rec.cargoClass || String(rec.cargoClass).trim() === '') errors.push('cargo class is required');
  if (!rec.voyageRef || String(rec.voyageRef).trim() === '') errors.push('voyage ref is required');
  if (!rec.perilCode || String(rec.perilCode).trim() === '') errors.push('peril code is required');
  return errors;
}

export function isOffshoreCarrierWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshoreCarrierWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isOffshoreCarrierWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isOffshoreCarrierWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isOffshoreCarrierWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isOffshoreCarrierWithinAppetite4(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

