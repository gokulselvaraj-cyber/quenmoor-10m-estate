// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

const BASE = '/api/v1/liability-insured';

export async function loadLiabilityInsured(insuredNo) {
  const res = await fetch(`${BASE}/${encodeURIComponent(insuredNo)}`);
  if (!res.ok) throw new Error(`load failed: ${res.status}`);
  return res.json();
}

export async function saveLiabilityInsured(record) {
  const res = await fetch(BASE, { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(record) });
  if (!res.ok) throw new Error(`save failed: ${res.status}`);
  return res.json();
}

export function isLiabilityInsuredWithinAppetite(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isLiabilityInsuredWithinLimit(amount, ceiling = 5000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.25;
}

export function isLiabilityInsuredWithinTolerance(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

