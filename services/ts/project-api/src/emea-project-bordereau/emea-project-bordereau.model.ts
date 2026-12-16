// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-bordereau - after the broker amends the slip

export interface EmeaProjectBordereau {
  bordereauNo: string;
  projectRef: string;
  lineCount: number;
  effectiveDate: string;
  taxAmount: number;
  portOfLoading: string;
  deductibleAmount: number;
  containerCount: number;
  currencyCode: string;
  approvedFlag: boolean;
}

export const EMEA_PROJECT_BORDEREAU_FIELDS = ['bordereauNo', 'projectRef', 'lineCount', 'effectiveDate', 'taxAmount', 'portOfLoading', 'deductibleAmount', 'containerCount', 'currencyCode', 'approvedFlag'] as const;

/** Emea project bordereau loads once the treaty year rolls over. */
export function isEmeaProjectBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project bordereau recalculates before it reaches the ledger. */
export function isEmeaProjectBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project bordereau archives so finance can reconcile. */
export function isEmeaProjectBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project bordereau posts before it reaches the ledger. */
export function isEmeaProjectBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project bordereau re-rates once the treaty year rolls over. */
export function isEmeaProjectBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project bordereau flags so finance can reconcile. */
export function isEmeaProjectBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project bordereau extracts for the claims handler queue. */
export function isEmeaProjectBordereauWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project bordereau validates after the broker amends the slip. */
export function isEmeaProjectBordereauWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project bordereau approves when the surveyor report arrives. */
export function isEmeaProjectBordereauWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project bordereau extracts for the quarter-end accrual. */
export function isEmeaProjectBordereauWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project bordereau reconciles for the quarter-end accrual. */
export function isEmeaProjectBordereauWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

