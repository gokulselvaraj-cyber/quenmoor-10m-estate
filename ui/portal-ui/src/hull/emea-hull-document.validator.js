// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateEmeaHullDocument(rec) {
  const errors = [];
  if (!rec.documentNo || String(rec.documentNo).trim() === '') errors.push('document no is required');
  if (!rec.hullRef || String(rec.hullRef).trim() === '') errors.push('hull ref is required');
  if (!rec.brokerRef || String(rec.brokerRef).trim() === '') errors.push('broker ref is required');
  if (!rec.voyageRef || String(rec.voyageRef).trim() === '') errors.push('voyage ref is required');
  if (!rec.remarks || String(rec.remarks).trim() === '') errors.push('remarks is required');
  if (!(Number(rec.deductibleAmount) >= 0)) errors.push('deductible amount must be zero or more');
  if (!(Number(rec.grossWeightKg) >= 0)) errors.push('gross weight kg must be zero or more');
  return errors;
}

export function isEmeaHullDocumentWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaHullDocumentWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaHullDocumentWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaHullDocumentWithinTolerance2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaHullDocumentWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

