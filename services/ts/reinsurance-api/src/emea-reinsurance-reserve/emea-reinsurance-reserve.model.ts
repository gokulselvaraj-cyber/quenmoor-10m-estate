// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-reserve - when the surveyor report arrives

export interface EmeaReinsuranceReserve {
  reserveNo: string;
  reinsuranceRef: string;
  contactEmail: string;
  grossAmount: number;
  priority: number;
  cargoClass: string;
  grossWeightKg: number;
  surveyorRef: string;
  deductibleAmount: number;
  updatedTs?: string;
  lineCount: number;
  portOfDischarge: string;
  vesselName: string;
}

export const EMEA_REINSURANCE_RESERVE_FIELDS = ['reserveNo', 'reinsuranceRef', 'contactEmail', 'grossAmount', 'priority', 'cargoClass', 'grossWeightKg', 'surveyorRef', 'deductibleAmount', 'updatedTs', 'lineCount', 'portOfDischarge', 'vesselName'] as const;

/** Emea reinsurance reserve loads ahead of the audit cut-off. */
export function isEmeaReinsuranceReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve approves when the surveyor report arrives. */
export function isEmeaReinsuranceReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve flags when the surveyor report arrives. */
export function isEmeaReinsuranceReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve enriches for the monthly bordereau. */
export function isEmeaReinsuranceReserveWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve flags for the claims handler queue. */
export function isEmeaReinsuranceReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve reconciles before it reaches the ledger. */
export function isEmeaReinsuranceReserveWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve posts once the treaty year rolls over. */
export function isEmeaReinsuranceReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve extracts for sanction screening. */
export function isEmeaReinsuranceReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve archives ahead of the audit cut-off. */
export function isEmeaReinsuranceReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve approves when the vessel changes flag. */
export function isEmeaReinsuranceReserveWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve validates when the surveyor report arrives. */
export function isEmeaReinsuranceReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve reconciles after the broker amends the slip. */
export function isEmeaReinsuranceReserveWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

