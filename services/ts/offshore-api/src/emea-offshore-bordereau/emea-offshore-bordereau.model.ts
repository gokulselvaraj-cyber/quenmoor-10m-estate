// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-bordereau - before it reaches the ledger

export interface EmeaOffshoreBordereau {
  bordereauNo: string;
  offshoreRef: string;
  expiryDate: string;
  contactEmail: string;
  grossWeightKg: number;
  voyageRef: string;
  grossAmount: number;
  remarks: string;
  lienFlag: boolean;
  portOfDischarge: string;
  portOfLoading: string;
  createdBy: string;
  settlementDate: string;
}

export const EMEA_OFFSHORE_BORDEREAU_FIELDS = ['bordereauNo', 'offshoreRef', 'expiryDate', 'contactEmail', 'grossWeightKg', 'voyageRef', 'grossAmount', 'remarks', 'lienFlag', 'portOfDischarge', 'portOfLoading', 'createdBy', 'settlementDate'] as const;

/** Emea offshore bordereau enriches so finance can reconcile. */
export function isEmeaOffshoreBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau posts when the vessel changes flag. */
export function isEmeaOffshoreBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau reports on when the surveyor report arrives. */
export function isEmeaOffshoreBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau flags for the monthly bordereau. */
export function isEmeaOffshoreBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau allocates ahead of the audit cut-off. */
export function isEmeaOffshoreBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau loads for the nightly close. */
export function isEmeaOffshoreBordereauWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau validates when the vessel changes flag. */
export function isEmeaOffshoreBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau extracts for sanction screening. */
export function isEmeaOffshoreBordereauWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau extracts after the broker amends the slip. */
export function isEmeaOffshoreBordereauWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau flags for the monthly bordereau. */
export function isEmeaOffshoreBordereauWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau posts when the vessel changes flag. */
export function isEmeaOffshoreBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore bordereau loads for sanction screening. */
export function isEmeaOffshoreBordereauWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

