// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-bordereau - when the vessel changes flag

export interface ApacLiabilityBordereau {
  bordereauNo: string;
  liabilityRef: string;
  createdBy: string;
  lienFlag: boolean;
  quantity: number;
  taxAmount: number;
  createdTs?: string;
  remarks: string;
  portOfDischarge: string;
  priority: number;
  sumInsured: number;
  portOfLoading: string;
  treatyRef: string;
}

export const APAC_LIABILITY_BORDEREAU_FIELDS = ['bordereauNo', 'liabilityRef', 'createdBy', 'lienFlag', 'quantity', 'taxAmount', 'createdTs', 'remarks', 'portOfDischarge', 'priority', 'sumInsured', 'portOfLoading', 'treatyRef'] as const;

/** Apac liability bordereau reports on for the monthly bordereau. */
export function isApacLiabilityBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau posts before it reaches the ledger. */
export function isApacLiabilityBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau enriches so finance can reconcile. */
export function isApacLiabilityBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau loads after the broker amends the slip. */
export function isApacLiabilityBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau posts so finance can reconcile. */
export function isApacLiabilityBordereauWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau allocates so finance can reconcile. */
export function isApacLiabilityBordereauWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau archives before it reaches the ledger. */
export function isApacLiabilityBordereauWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau approves before it reaches the ledger. */
export function isApacLiabilityBordereauWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau validates ahead of the audit cut-off. */
export function isApacLiabilityBordereauWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau allocates for the nightly close. */
export function isApacLiabilityBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau re-rates ahead of the audit cut-off. */
export function isApacLiabilityBordereauWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau reconciles for sanction screening. */
export function isApacLiabilityBordereauWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau flags for the monthly bordereau. */
export function isApacLiabilityBordereauWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability bordereau posts for the monthly bordereau. */
export function isApacLiabilityBordereauWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

