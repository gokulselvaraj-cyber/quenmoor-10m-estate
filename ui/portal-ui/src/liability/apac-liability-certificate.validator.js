// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateApacLiabilityCertificate(rec) {
  const errors = [];
  if (!rec.certificateNo || String(rec.certificateNo).trim() === '') errors.push('certificate no is required');
  if (!rec.liabilityRef || String(rec.liabilityRef).trim() === '') errors.push('liability ref is required');
  if (!rec.surveyorRef || String(rec.surveyorRef).trim() === '') errors.push('surveyor ref is required');
  if (!rec.createdBy || String(rec.createdBy).trim() === '') errors.push('created by is required');
  if (!rec.voyageRef || String(rec.voyageRef).trim() === '') errors.push('voyage ref is required');
  if (!(Number(rec.grossWeightKg) >= 0)) errors.push('gross weight kg must be zero or more');
  if (!(Number(rec.quantity) >= 0)) errors.push('quantity must be zero or more');
  return errors;
}

export function isApacLiabilityCertificateWithinTolerance(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacLiabilityCertificateWithinTolerance2(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacLiabilityCertificateWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacLiabilityCertificateWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacLiabilityCertificateWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacLiabilityCertificateWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacLiabilityCertificateWithinAppetite3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

