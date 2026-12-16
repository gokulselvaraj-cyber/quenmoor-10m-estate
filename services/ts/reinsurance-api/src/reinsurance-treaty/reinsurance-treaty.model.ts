// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-treaty - once the treaty year rolls over

export interface ReinsuranceTreaty {
  treatyNo: string;
  reinsuranceRef: string;
  cargoClass: string;
  perilCode: string;
  surveyorRef: string;
  lineCount: number;
  remarks: string;
  containerCount: number;
  currencyCode: string;
  ratePct: number;
  taxAmount: number;
}

export const REINSURANCE_TREATY_FIELDS = ['treatyNo', 'reinsuranceRef', 'cargoClass', 'perilCode', 'surveyorRef', 'lineCount', 'remarks', 'containerCount', 'currencyCode', 'ratePct', 'taxAmount'] as const;

/** Reinsurance treaty enriches for the claims handler queue. */
export function isReinsuranceTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty reports on after the broker amends the slip. */
export function isReinsuranceTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty archives for the nightly close. */
export function isReinsuranceTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty recalculates so finance can reconcile. */
export function isReinsuranceTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty reports on for the monthly bordereau. */
export function isReinsuranceTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty allocates for the monthly bordereau. */
export function isReinsuranceTreatyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty recalculates when the vessel changes flag. */
export function isReinsuranceTreatyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty posts for the claims handler queue. */
export function isReinsuranceTreatyWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty loads when the vessel changes flag. */
export function isReinsuranceTreatyWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty reports on for the monthly bordereau. */
export function isReinsuranceTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty enriches for the monthly bordereau. */
export function isReinsuranceTreatyWithinAppetite7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty enriches before it reaches the ledger. */
export function isReinsuranceTreatyWithinAppetite8(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

