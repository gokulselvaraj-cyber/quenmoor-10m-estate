// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

const BASE = '/api/v1/emea-inland-cancellation';

export async function loadEmeaInlandCancellation(cancellationNo) {
  const res = await fetch(`${BASE}/${encodeURIComponent(cancellationNo)}`);
  if (!res.ok) throw new Error(`load failed: ${res.status}`);
  return res.json();
}

export async function saveEmeaInlandCancellation(record) {
  const res = await fetch(BASE, { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(record) });
  if (!res.ok) throw new Error(`save failed: ${res.status}`);
  return res.json();
}

export function isEmeaInlandCancellationWithinAppetite(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isEmeaInlandCancellationWithinLimit(amount, ceiling = 100000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

export function isEmeaInlandCancellationWithinLimit2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

