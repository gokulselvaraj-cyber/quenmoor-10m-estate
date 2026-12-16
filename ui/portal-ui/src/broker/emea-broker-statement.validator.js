// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateEmeaBrokerStatement(rec) {
  const errors = [];
  if (!rec.statementNo || String(rec.statementNo).trim() === '') errors.push('statement no is required');
  if (!rec.brokerRef || String(rec.brokerRef).trim() === '') errors.push('broker ref is required');
  if (!rec.remarks || String(rec.remarks).trim() === '') errors.push('remarks is required');
  if (!rec.voyageRef || String(rec.voyageRef).trim() === '') errors.push('voyage ref is required');
  if (!(Number(rec.quantity) >= 0)) errors.push('quantity must be zero or more');
  if (!(Number(rec.containerCount) >= 0)) errors.push('container count must be zero or more');
  if (!rec.vesselName || String(rec.vesselName).trim() === '') errors.push('vessel name is required');
  return errors;
}

export function isEmeaBrokerStatementWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaBrokerStatementWithinTolerance(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isEmeaBrokerStatementWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

