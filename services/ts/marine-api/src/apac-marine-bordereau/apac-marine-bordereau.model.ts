// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-bordereau - for the nightly close

export interface ApacMarineBordereau {
  bordereauNo: string;
  marineRef: string;
  perilCode: string;
  portOfDischarge: string;
  containerCount: number;
  statusCode: string;
  ratePct: number;
  updatedTs?: string;
  portOfLoading: string;
  countryCode: string;
  currencyCode: string;
  expiryDate: string;
  effectiveDate: string;
  surveyorRef: string;
}

export const APAC_MARINE_BORDEREAU_FIELDS = ['bordereauNo', 'marineRef', 'perilCode', 'portOfDischarge', 'containerCount', 'statusCode', 'ratePct', 'updatedTs', 'portOfLoading', 'countryCode', 'currencyCode', 'expiryDate', 'effectiveDate', 'surveyorRef'] as const;

/** Apac marine bordereau reconciles for the monthly bordereau. */
export function isApacMarineBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau reports on for the nightly close. */
export function isApacMarineBordereauWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau reverses before it reaches the ledger. */
export function isApacMarineBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau reverses for the quarter-end accrual. */
export function isApacMarineBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau archives once the treaty year rolls over. */
export function isApacMarineBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau validates when the vessel changes flag. */
export function isApacMarineBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau extracts when the surveyor report arrives. */
export function isApacMarineBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau flags ahead of the audit cut-off. */
export function isApacMarineBordereauWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau flags ahead of the audit cut-off. */
export function isApacMarineBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau flags ahead of the audit cut-off. */
export function isApacMarineBordereauWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau allocates when the vessel changes flag. */
export function isApacMarineBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau archives for the monthly bordereau. */
export function isApacMarineBordereauWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine bordereau allocates for sanction screening. */
export function isApacMarineBordereauWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

