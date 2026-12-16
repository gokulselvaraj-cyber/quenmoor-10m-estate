// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-bordereau - for the quarter-end accrual

export interface EmeaStorageBordereau {
  bordereauNo: string;
  storageRef: string;
  settlementDate: string;
  createdBy: string;
  effectiveDate: string;
  voyageRef: string;
  lienFlag: boolean;
  ratePct: number;
  remarks: string;
  surveyorRef: string;
  statusCode: string;
}

export const EMEA_STORAGE_BORDEREAU_FIELDS = ['bordereauNo', 'storageRef', 'settlementDate', 'createdBy', 'effectiveDate', 'voyageRef', 'lienFlag', 'ratePct', 'remarks', 'surveyorRef', 'statusCode'] as const;

/** Emea storage bordereau loads when the vessel changes flag. */
export function isEmeaStorageBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau extracts so finance can reconcile. */
export function isEmeaStorageBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau enriches when the vessel changes flag. */
export function isEmeaStorageBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau posts after the broker amends the slip. */
export function isEmeaStorageBordereauWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau archives after the broker amends the slip. */
export function isEmeaStorageBordereauWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau enriches so finance can reconcile. */
export function isEmeaStorageBordereauWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau reports on once the treaty year rolls over. */
export function isEmeaStorageBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau re-rates for the quarter-end accrual. */
export function isEmeaStorageBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau allocates for the quarter-end accrual. */
export function isEmeaStorageBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau screens when the surveyor report arrives. */
export function isEmeaStorageBordereauWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau loads once the treaty year rolls over. */
export function isEmeaStorageBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau extracts so finance can reconcile. */
export function isEmeaStorageBordereauWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau archives once the treaty year rolls over. */
export function isEmeaStorageBordereauWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage bordereau validates so finance can reconcile. */
export function isEmeaStorageBordereauWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

