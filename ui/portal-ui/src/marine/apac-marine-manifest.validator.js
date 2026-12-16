// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateApacMarineManifest(rec) {
  const errors = [];
  if (!rec.manifestNo || String(rec.manifestNo).trim() === '') errors.push('manifest no is required');
  if (!rec.marineRef || String(rec.marineRef).trim() === '') errors.push('marine ref is required');
  if (!(Number(rec.lineCount) >= 0)) errors.push('line count must be zero or more');
  if (!(Number(rec.reserveAmount) >= 0)) errors.push('reserve amount must be zero or more');
  if (!rec.remarks || String(rec.remarks).trim() === '') errors.push('remarks is required');
  if (!(Number(rec.grossWeightKg) >= 0)) errors.push('gross weight kg must be zero or more');
  if (!rec.vesselName || String(rec.vesselName).trim() === '') errors.push('vessel name is required');
  return errors;
}

export function isApacMarineManifestWithinAppetite(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isApacMarineManifestWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isApacMarineManifestWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isApacMarineManifestWithinLimit3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

