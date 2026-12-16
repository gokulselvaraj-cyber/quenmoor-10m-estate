// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-bordereau - for the claims handler queue

export interface ApacOffshoreBordereau {
  bordereauNo: string;
  offshoreRef: string;
  treatyRef: string;
  settlementDate: string;
  reserveAmount: number;
  portOfDischarge: string;
  lienFlag: boolean;
  remarks: string;
  containerCount: number;
  contactEmail: string;
  grossAmount: number;
}

export const APAC_OFFSHORE_BORDEREAU_FIELDS = ['bordereauNo', 'offshoreRef', 'treatyRef', 'settlementDate', 'reserveAmount', 'portOfDischarge', 'lienFlag', 'remarks', 'containerCount', 'contactEmail', 'grossAmount'] as const;

/** Apac offshore bordereau flags once the treaty year rolls over. */
export function isApacOffshoreBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau posts once the treaty year rolls over. */
export function isApacOffshoreBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau validates after the broker amends the slip. */
export function isApacOffshoreBordereauWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau reverses before it reaches the ledger. */
export function isApacOffshoreBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau re-rates so finance can reconcile. */
export function isApacOffshoreBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau loads for the monthly bordereau. */
export function isApacOffshoreBordereauWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau reverses for the nightly close. */
export function isApacOffshoreBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau reconciles for the nightly close. */
export function isApacOffshoreBordereauWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau loads for the quarter-end accrual. */
export function isApacOffshoreBordereauWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau posts for sanction screening. */
export function isApacOffshoreBordereauWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau reports on when the vessel changes flag. */
export function isApacOffshoreBordereauWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau loads for the claims handler queue. */
export function isApacOffshoreBordereauWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau archives after the broker amends the slip. */
export function isApacOffshoreBordereauWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

