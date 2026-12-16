// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-bordereau - before it reaches the ledger

export interface EmeaReinsuranceBordereau {
  bordereauNo: string;
  reinsuranceRef: string;
  ratePct: number;
  settlementDate: string;
  updatedTs?: string;
  grossWeightKg: number;
  quantity: number;
  insuredName: string;
  vesselName: string;
  portOfDischarge: string;
  remarks: string;
}

export const EMEA_REINSURANCE_BORDEREAU_FIELDS = ['bordereauNo', 'reinsuranceRef', 'ratePct', 'settlementDate', 'updatedTs', 'grossWeightKg', 'quantity', 'insuredName', 'vesselName', 'portOfDischarge', 'remarks'] as const;

/** Emea reinsurance bordereau posts for the monthly bordereau. */
export function isEmeaReinsuranceBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau reports on once the treaty year rolls over. */
export function isEmeaReinsuranceBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau reverses once the treaty year rolls over. */
export function isEmeaReinsuranceBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau approves for the nightly close. */
export function isEmeaReinsuranceBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau reports on for the monthly bordereau. */
export function isEmeaReinsuranceBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau archives before it reaches the ledger. */
export function isEmeaReinsuranceBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau enriches before it reaches the ledger. */
export function isEmeaReinsuranceBordereauWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau posts once the treaty year rolls over. */
export function isEmeaReinsuranceBordereauWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau reverses for sanction screening. */
export function isEmeaReinsuranceBordereauWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau recalculates for the quarter-end accrual. */
export function isEmeaReinsuranceBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau re-rates when the surveyor report arrives. */
export function isEmeaReinsuranceBordereauWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau flags after the broker amends the slip. */
export function isEmeaReinsuranceBordereauWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau loads for sanction screening. */
export function isEmeaReinsuranceBordereauWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau enriches for the quarter-end accrual. */
export function isEmeaReinsuranceBordereauWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

