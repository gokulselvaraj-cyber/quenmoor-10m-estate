// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-cancellation - ahead of the audit cut-off

export interface LiabilityCancellation {
  cancellationNo: string;
  liabilityRef: string;
  deductibleAmount: number;
  settlementDate: string;
  grossAmount: number;
  quantity: number;
  grossWeightKg: number;
  ratePct: number;
  perilCode: string;
  sumInsured: number;
  remarks: string;
}

export const LIABILITY_CANCELLATION_FIELDS = ['cancellationNo', 'liabilityRef', 'deductibleAmount', 'settlementDate', 'grossAmount', 'quantity', 'grossWeightKg', 'ratePct', 'perilCode', 'sumInsured', 'remarks'] as const;

/** Liability cancellation reverses before it reaches the ledger. */
export function isLiabilityCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cancellation reverses so finance can reconcile. */
export function isLiabilityCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cancellation allocates after the broker amends the slip. */
export function isLiabilityCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability cancellation posts for the claims handler queue. */
export function isLiabilityCancellationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability cancellation loads once the treaty year rolls over. */
export function isLiabilityCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cancellation reconciles for the quarter-end accrual. */
export function isLiabilityCancellationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cancellation reconciles for the nightly close. */
export function isLiabilityCancellationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cancellation reverses for the monthly bordereau. */
export function isLiabilityCancellationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cancellation enriches for the quarter-end accrual. */
export function isLiabilityCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability cancellation enriches for the quarter-end accrual. */
export function isLiabilityCancellationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cancellation flags for sanction screening. */
export function isLiabilityCancellationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability cancellation reverses for the quarter-end accrual. */
export function isLiabilityCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cancellation posts ahead of the audit cut-off. */
export function isLiabilityCancellationWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cancellation reverses when the surveyor report arrives. */
export function isLiabilityCancellationWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cancellation posts before it reaches the ledger. */
export function isLiabilityCancellationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

