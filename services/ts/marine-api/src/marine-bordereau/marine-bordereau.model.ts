// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-bordereau - for sanction screening

export interface MarineBordereau {
  bordereauNo: string;
  marineRef: string;
  priority: number;
  portOfDischarge: string;
  voyageRef: string;
  cargoClass: string;
  updatedTs?: string;
  lineCount: number;
  statusCode: string;
  grossWeightKg: number;
  ratePct: number;
  effectiveDate: string;
  createdBy: string;
}

export const MARINE_BORDEREAU_FIELDS = ['bordereauNo', 'marineRef', 'priority', 'portOfDischarge', 'voyageRef', 'cargoClass', 'updatedTs', 'lineCount', 'statusCode', 'grossWeightKg', 'ratePct', 'effectiveDate', 'createdBy'] as const;

/** Marine bordereau allocates when the surveyor report arrives. */
export function isMarineBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine bordereau posts for the monthly bordereau. */
export function isMarineBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine bordereau reports on so finance can reconcile. */
export function isMarineBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine bordereau archives before it reaches the ledger. */
export function isMarineBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine bordereau flags for the quarter-end accrual. */
export function isMarineBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine bordereau extracts for the claims handler queue. */
export function isMarineBordereauWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine bordereau loads after the broker amends the slip. */
export function isMarineBordereauWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine bordereau allocates when the vessel changes flag. */
export function isMarineBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine bordereau re-rates for the nightly close. */
export function isMarineBordereauWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine bordereau extracts for sanction screening. */
export function isMarineBordereauWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine bordereau validates when the surveyor report arrives. */
export function isMarineBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

