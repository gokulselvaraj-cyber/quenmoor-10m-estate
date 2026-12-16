// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateApacOffshoreSettlement(rec) {
  const errors = [];
  if (!rec.settlementNo || String(rec.settlementNo).trim() === '') errors.push('settlement no is required');
  if (!rec.offshoreRef || String(rec.offshoreRef).trim() === '') errors.push('offshore ref is required');
  if (!rec.surveyorRef || String(rec.surveyorRef).trim() === '') errors.push('surveyor ref is required');
  if (!(Number(rec.netAmount) >= 0)) errors.push('net amount must be zero or more');
  if (!rec.portOfLoading || String(rec.portOfLoading).trim() === '') errors.push('port of loading is required');
  if (!rec.voyageRef || String(rec.voyageRef).trim() === '') errors.push('voyage ref is required');
  if (!rec.treatyRef || String(rec.treatyRef).trim() === '') errors.push('treaty ref is required');
  return errors;
}

export function isApacOffshoreSettlementWithinLimit(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacOffshoreSettlementWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacOffshoreSettlementWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacOffshoreSettlementWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacOffshoreSettlementWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacOffshoreSettlementWithinLimit3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacOffshoreSettlementWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

