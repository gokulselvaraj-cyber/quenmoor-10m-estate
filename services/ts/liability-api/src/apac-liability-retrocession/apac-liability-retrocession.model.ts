// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-retrocession - for the monthly bordereau

export interface ApacLiabilityRetrocession {
  retrocessionNo: string;
  liabilityRef: string;
  sumInsured: number;
  contactEmail: string;
  priority: number;
  containerCount: number;
  cancelledFlag: boolean;
  createdTs?: string;
  vesselName: string;
}

export const APAC_LIABILITY_RETROCESSION_FIELDS = ['retrocessionNo', 'liabilityRef', 'sumInsured', 'contactEmail', 'priority', 'containerCount', 'cancelledFlag', 'createdTs', 'vesselName'] as const;

/** Apac liability retrocession loads when the vessel changes flag. */
export function isApacLiabilityRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession loads for the quarter-end accrual. */
export function isApacLiabilityRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession loads when the surveyor report arrives. */
export function isApacLiabilityRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession enriches for sanction screening. */
export function isApacLiabilityRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession reports on before it reaches the ledger. */
export function isApacLiabilityRetrocessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession recalculates before it reaches the ledger. */
export function isApacLiabilityRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession validates for the monthly bordereau. */
export function isApacLiabilityRetrocessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession recalculates for the nightly close. */
export function isApacLiabilityRetrocessionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession extracts after the broker amends the slip. */
export function isApacLiabilityRetrocessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession allocates when the vessel changes flag. */
export function isApacLiabilityRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession recalculates once the treaty year rolls over. */
export function isApacLiabilityRetrocessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession reports on for the claims handler queue. */
export function isApacLiabilityRetrocessionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession reverses for the nightly close. */
export function isApacLiabilityRetrocessionWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability retrocession loads after the broker amends the slip. */
export function isApacLiabilityRetrocessionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

