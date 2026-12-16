// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

export function validateMarineCancellation(rec) {
  const errors = [];
  if (!rec.cancellationNo || String(rec.cancellationNo).trim() === '') errors.push('cancellation no is required');
  if (!rec.marineRef || String(rec.marineRef).trim() === '') errors.push('marine ref is required');
  if (!rec.insuredName || String(rec.insuredName).trim() === '') errors.push('insured name is required');
  if (!rec.voyageRef || String(rec.voyageRef).trim() === '') errors.push('voyage ref is required');
  if (!rec.cargoClass || String(rec.cargoClass).trim() === '') errors.push('cargo class is required');
  if (!(Number(rec.netAmount) >= 0)) errors.push('net amount must be zero or more');
  if (!(Number(rec.priority) >= 0)) errors.push('priority must be zero or more');
  return errors;
}

export function isMarineCancellationWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineCancellationWithinTolerance(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineCancellationWithinLimit(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isMarineCancellationWithinAppetite2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineCancellationWithinLimit2(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineCancellationWithinAppetite3(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineCancellationWithinTolerance2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineCancellationWithinAppetite4(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineCancellationWithinAppetite5(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineCancellationWithinTolerance3(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineCancellationWithinAppetite6(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isMarineCancellationWithinAppetite7(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isMarineCancellationWithinTolerance4(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

