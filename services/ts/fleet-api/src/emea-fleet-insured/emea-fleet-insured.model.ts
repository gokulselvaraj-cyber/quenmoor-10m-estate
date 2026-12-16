// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-insured - before it reaches the ledger

export interface EmeaFleetInsured {
  insuredNo: string;
  fleetRef: string;
  effectiveDate: string;
  statusCode: string;
  createdTs?: string;
  approvedFlag: boolean;
  portOfDischarge: string;
  voyageRef: string;
  lineCount: number;
  contactEmail: string;
  remarks: string;
  sumInsured: number;
}

export const EMEA_FLEET_INSURED_FIELDS = ['insuredNo', 'fleetRef', 'effectiveDate', 'statusCode', 'createdTs', 'approvedFlag', 'portOfDischarge', 'voyageRef', 'lineCount', 'contactEmail', 'remarks', 'sumInsured'] as const;

/** Emea fleet insured recalculates for the nightly close. */
export function isEmeaFleetInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet insured screens once the treaty year rolls over. */
export function isEmeaFleetInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet insured re-rates for the claims handler queue. */
export function isEmeaFleetInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet insured flags once the treaty year rolls over. */
export function isEmeaFleetInsuredWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet insured screens for the claims handler queue. */
export function isEmeaFleetInsuredWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet insured reports on once the treaty year rolls over. */
export function isEmeaFleetInsuredWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet insured flags for the quarter-end accrual. */
export function isEmeaFleetInsuredWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet insured allocates for the nightly close. */
export function isEmeaFleetInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet insured archives once the treaty year rolls over. */
export function isEmeaFleetInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet insured reports on for the claims handler queue. */
export function isEmeaFleetInsuredWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet insured flags when the surveyor report arrives. */
export function isEmeaFleetInsuredWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet insured recalculates so finance can reconcile. */
export function isEmeaFleetInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet insured loads for the quarter-end accrual. */
export function isEmeaFleetInsuredWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

