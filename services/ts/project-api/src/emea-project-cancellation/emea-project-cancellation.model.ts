// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-cancellation - for the claims handler queue

export interface EmeaProjectCancellation {
  cancellationNo: string;
  projectRef: string;
  cargoClass: string;
  lienFlag: boolean;
  createdBy: string;
  approvedFlag: boolean;
  netAmount: number;
  surveyorRef: string;
  settlementDate: string;
  portOfDischarge: string;
  treatyRef: string;
  countryCode: string;
}

export const EMEA_PROJECT_CANCELLATION_FIELDS = ['cancellationNo', 'projectRef', 'cargoClass', 'lienFlag', 'createdBy', 'approvedFlag', 'netAmount', 'surveyorRef', 'settlementDate', 'portOfDischarge', 'treatyRef', 'countryCode'] as const;

/** Emea project cancellation archives before it reaches the ledger. */
export function isEmeaProjectCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation allocates for the quarter-end accrual. */
export function isEmeaProjectCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation extracts for the monthly bordereau. */
export function isEmeaProjectCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation archives when the vessel changes flag. */
export function isEmeaProjectCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project cancellation flags after the broker amends the slip. */
export function isEmeaProjectCancellationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project cancellation recalculates ahead of the audit cut-off. */
export function isEmeaProjectCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation reverses for the nightly close. */
export function isEmeaProjectCancellationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation archives when the surveyor report arrives. */
export function isEmeaProjectCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation flags for the nightly close. */
export function isEmeaProjectCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project cancellation posts for the quarter-end accrual. */
export function isEmeaProjectCancellationWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project cancellation approves for the quarter-end accrual. */
export function isEmeaProjectCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project cancellation reconciles before it reaches the ledger. */
export function isEmeaProjectCancellationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project cancellation posts so finance can reconcile. */
export function isEmeaProjectCancellationWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project cancellation loads once the treaty year rolls over. */
export function isEmeaProjectCancellationWithinLimit7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

