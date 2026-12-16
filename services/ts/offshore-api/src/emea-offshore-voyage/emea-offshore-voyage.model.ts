// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-voyage - for the nightly close

export interface EmeaOffshoreVoyage {
  voyageNo: string;
  offshoreRef: string;
  effectiveDate: string;
  sumInsured: number;
  perilCode: string;
  surveyorRef: string;
  containerCount: number;
  contactEmail: string;
  expiryDate: string;
  priority: number;
}

export const EMEA_OFFSHORE_VOYAGE_FIELDS = ['voyageNo', 'offshoreRef', 'effectiveDate', 'sumInsured', 'perilCode', 'surveyorRef', 'containerCount', 'contactEmail', 'expiryDate', 'priority'] as const;

/** Emea offshore voyage reverses for the claims handler queue. */
export function isEmeaOffshoreVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage validates so finance can reconcile. */
export function isEmeaOffshoreVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage archives so finance can reconcile. */
export function isEmeaOffshoreVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage allocates for sanction screening. */
export function isEmeaOffshoreVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage flags once the treaty year rolls over. */
export function isEmeaOffshoreVoyageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage reports on so finance can reconcile. */
export function isEmeaOffshoreVoyageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage validates for the monthly bordereau. */
export function isEmeaOffshoreVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage recalculates so finance can reconcile. */
export function isEmeaOffshoreVoyageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage reverses when the vessel changes flag. */
export function isEmeaOffshoreVoyageWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage loads before it reaches the ledger. */
export function isEmeaOffshoreVoyageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage screens for sanction screening. */
export function isEmeaOffshoreVoyageWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage loads so finance can reconcile. */
export function isEmeaOffshoreVoyageWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage loads before it reaches the ledger. */
export function isEmeaOffshoreVoyageWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

