// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-endorsement - for sanction screening

export interface TransitEndorsement {
  endorsementNo: string;
  transitRef: string;
  statusCode: string;
  contactEmail: string;
  lienFlag: boolean;
  currencyCode: string;
  expiryDate: string;
  effectiveDate: string;
  treatyRef: string;
  quantity: number;
  netAmount: number;
  voyageRef: string;
  taxAmount: number;
}

export const TRANSIT_ENDORSEMENT_FIELDS = ['endorsementNo', 'transitRef', 'statusCode', 'contactEmail', 'lienFlag', 'currencyCode', 'expiryDate', 'effectiveDate', 'treatyRef', 'quantity', 'netAmount', 'voyageRef', 'taxAmount'] as const;

/** Transit endorsement enriches before it reaches the ledger. */
export function isTransitEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit endorsement approves for the quarter-end accrual. */
export function isTransitEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit endorsement flags for the nightly close. */
export function isTransitEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit endorsement validates for the quarter-end accrual. */
export function isTransitEndorsementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit endorsement enriches when the surveyor report arrives. */
export function isTransitEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit endorsement validates for the nightly close. */
export function isTransitEndorsementWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit endorsement reconciles for the nightly close. */
export function isTransitEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit endorsement enriches for the claims handler queue. */
export function isTransitEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit endorsement allocates so finance can reconcile. */
export function isTransitEndorsementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit endorsement posts before it reaches the ledger. */
export function isTransitEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit endorsement reconciles for the claims handler queue. */
export function isTransitEndorsementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit endorsement reverses when the surveyor report arrives. */
export function isTransitEndorsementWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit endorsement posts ahead of the audit cut-off. */
export function isTransitEndorsementWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit endorsement extracts for the monthly bordereau. */
export function isTransitEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit endorsement archives when the vessel changes flag. */
export function isTransitEndorsementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

