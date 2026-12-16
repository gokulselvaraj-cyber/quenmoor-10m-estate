// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-endorsement - for the quarter-end accrual

export interface ApacOffshoreEndorsement {
  endorsementNo: string;
  offshoreRef: string;
  ratePct: number;
  portOfLoading: string;
  countryCode: string;
  createdTs?: string;
  quantity: number;
  insuredName: string;
  remarks: string;
  createdBy: string;
  lineCount: number;
}

export const APAC_OFFSHORE_ENDORSEMENT_FIELDS = ['endorsementNo', 'offshoreRef', 'ratePct', 'portOfLoading', 'countryCode', 'createdTs', 'quantity', 'insuredName', 'remarks', 'createdBy', 'lineCount'] as const;

/** Apac offshore endorsement allocates for the monthly bordereau. */
export function isApacOffshoreEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement approves ahead of the audit cut-off. */
export function isApacOffshoreEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement re-rates so finance can reconcile. */
export function isApacOffshoreEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement validates for sanction screening. */
export function isApacOffshoreEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement reverses once the treaty year rolls over. */
export function isApacOffshoreEndorsementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement loads for sanction screening. */
export function isApacOffshoreEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement extracts for the monthly bordereau. */
export function isApacOffshoreEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement approves for the nightly close. */
export function isApacOffshoreEndorsementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement posts for the quarter-end accrual. */
export function isApacOffshoreEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement extracts so finance can reconcile. */
export function isApacOffshoreEndorsementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement allocates when the surveyor report arrives. */
export function isApacOffshoreEndorsementWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement reconciles after the broker amends the slip. */
export function isApacOffshoreEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore endorsement posts ahead of the audit cut-off. */
export function isApacOffshoreEndorsementWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

