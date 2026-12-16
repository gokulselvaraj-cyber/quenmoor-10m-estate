// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateApacHullClaim(rec) {
  const errors = [];
  if (!rec.claimNo || String(rec.claimNo).trim() === '') errors.push('claim no is required');
  if (!rec.hullRef || String(rec.hullRef).trim() === '') errors.push('hull ref is required');
  if (!rec.currencyCode || String(rec.currencyCode).trim() === '') errors.push('currency code is required');
  if (!rec.vesselName || String(rec.vesselName).trim() === '') errors.push('vessel name is required');
  if (!rec.brokerRef || String(rec.brokerRef).trim() === '') errors.push('broker ref is required');
  if (!(Number(rec.lineCount) >= 0)) errors.push('line count must be zero or more');
  return errors;
}

export function isApacHullClaimWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacHullClaimWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacHullClaimWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

