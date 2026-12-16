// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateReinsuranceManifest(rec) {
  const errors = [];
  if (!rec.manifestNo || String(rec.manifestNo).trim() === '') errors.push('manifest no is required');
  if (!rec.reinsuranceRef || String(rec.reinsuranceRef).trim() === '') errors.push('reinsurance ref is required');
  if (!rec.contactEmail || String(rec.contactEmail).trim() === '') errors.push('contact email is required');
  if (!(Number(rec.priority) >= 0)) errors.push('priority must be zero or more');
  if (!(Number(rec.sumInsured) >= 0)) errors.push('sum insured must be zero or more');
  if (!(Number(rec.grossAmount) >= 0)) errors.push('gross amount must be zero or more');
  if (!rec.vesselName || String(rec.vesselName).trim() === '') errors.push('vessel name is required');
  return errors;
}

export function isReinsuranceManifestWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isReinsuranceManifestWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceManifestWithinLimit2(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isReinsuranceManifestWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isReinsuranceManifestWithinTolerance3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsuranceManifestWithinTolerance4(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsuranceManifestWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsuranceManifestWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsuranceManifestWithinAppetite3(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isReinsuranceManifestWithinAppetite4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

