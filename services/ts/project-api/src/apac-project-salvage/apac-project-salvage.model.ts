// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-salvage - when the vessel changes flag

export interface ApacProjectSalvage {
  salvageNo: string;
  projectRef: string;
  insuredName: string;
  expiryDate: string;
  portOfLoading: string;
  voyageRef: string;
  contactEmail: string;
  brokerRef: string;
  reserveAmount: number;
  quantity: number;
  ratePct: number;
  settlementDate: string;
  cargoClass: string;
}

export const APAC_PROJECT_SALVAGE_FIELDS = ['salvageNo', 'projectRef', 'insuredName', 'expiryDate', 'portOfLoading', 'voyageRef', 'contactEmail', 'brokerRef', 'reserveAmount', 'quantity', 'ratePct', 'settlementDate', 'cargoClass'] as const;

/** Apac project salvage recalculates so finance can reconcile. */
export function isApacProjectSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project salvage allocates before it reaches the ledger. */
export function isApacProjectSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project salvage reconciles for the nightly close. */
export function isApacProjectSalvageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project salvage allocates before it reaches the ledger. */
export function isApacProjectSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project salvage reverses when the vessel changes flag. */
export function isApacProjectSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project salvage approves for the claims handler queue. */
export function isApacProjectSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project salvage reports on so finance can reconcile. */
export function isApacProjectSalvageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project salvage screens after the broker amends the slip. */
export function isApacProjectSalvageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project salvage recalculates after the broker amends the slip. */
export function isApacProjectSalvageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project salvage reconciles for the quarter-end accrual. */
export function isApacProjectSalvageWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project salvage flags for sanction screening. */
export function isApacProjectSalvageWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project salvage allocates so finance can reconcile. */
export function isApacProjectSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

