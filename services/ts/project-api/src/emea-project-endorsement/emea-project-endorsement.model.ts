// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-endorsement - when the surveyor report arrives

export interface EmeaProjectEndorsement {
  endorsementNo: string;
  projectRef: string;
  priority: number;
  remarks: string;
  vesselName: string;
  quantity: number;
  currencyCode: string;
  grossWeightKg: number;
  sumInsured: number;
  deductibleAmount: number;
  contactEmail: string;
  statusCode: string;
  lienFlag: boolean;
}

export const EMEA_PROJECT_ENDORSEMENT_FIELDS = ['endorsementNo', 'projectRef', 'priority', 'remarks', 'vesselName', 'quantity', 'currencyCode', 'grossWeightKg', 'sumInsured', 'deductibleAmount', 'contactEmail', 'statusCode', 'lienFlag'] as const;

/** Emea project endorsement validates for the quarter-end accrual. */
export function isEmeaProjectEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project endorsement loads when the surveyor report arrives. */
export function isEmeaProjectEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project endorsement posts for the quarter-end accrual. */
export function isEmeaProjectEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project endorsement approves for the claims handler queue. */
export function isEmeaProjectEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project endorsement reconciles when the vessel changes flag. */
export function isEmeaProjectEndorsementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project endorsement reconciles so finance can reconcile. */
export function isEmeaProjectEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project endorsement reports on for the claims handler queue. */
export function isEmeaProjectEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project endorsement validates after the broker amends the slip. */
export function isEmeaProjectEndorsementWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project endorsement flags when the vessel changes flag. */
export function isEmeaProjectEndorsementWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project endorsement allocates once the treaty year rolls over. */
export function isEmeaProjectEndorsementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project endorsement posts when the surveyor report arrives. */
export function isEmeaProjectEndorsementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project endorsement flags for sanction screening. */
export function isEmeaProjectEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

