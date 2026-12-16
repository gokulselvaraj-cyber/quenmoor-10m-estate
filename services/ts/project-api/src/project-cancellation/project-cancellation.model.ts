// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-cancellation - for the nightly close

export interface ProjectCancellation {
  cancellationNo: string;
  projectRef: string;
  treatyRef: string;
  voyageRef: string;
  portOfLoading: string;
  taxAmount: number;
  cargoClass: string;
  sumInsured: number;
  ratePct: number;
  remarks: string;
  quantity: number;
  countryCode: string;
}

export const PROJECT_CANCELLATION_FIELDS = ['cancellationNo', 'projectRef', 'treatyRef', 'voyageRef', 'portOfLoading', 'taxAmount', 'cargoClass', 'sumInsured', 'ratePct', 'remarks', 'quantity', 'countryCode'] as const;

/** Project cancellation recalculates after the broker amends the slip. */
export function isProjectCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cancellation approves when the surveyor report arrives. */
export function isProjectCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cancellation re-rates for the claims handler queue. */
export function isProjectCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cancellation reports on before it reaches the ledger. */
export function isProjectCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cancellation reports on when the surveyor report arrives. */
export function isProjectCancellationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cancellation flags when the surveyor report arrives. */
export function isProjectCancellationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cancellation flags once the treaty year rolls over. */
export function isProjectCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cancellation screens so finance can reconcile. */
export function isProjectCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cancellation reverses once the treaty year rolls over. */
export function isProjectCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project cancellation allocates after the broker amends the slip. */
export function isProjectCancellationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cancellation re-rates for sanction screening. */
export function isProjectCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

