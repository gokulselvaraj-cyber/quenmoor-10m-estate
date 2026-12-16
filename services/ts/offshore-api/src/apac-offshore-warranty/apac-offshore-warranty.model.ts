// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-warranty - for the nightly close

export interface ApacOffshoreWarranty {
  warrantyNo: string;
  offshoreRef: string;
  lineCount: number;
  brokerRef: string;
  perilCode: string;
  settlementDate: string;
  grossWeightKg: number;
  expiryDate: string;
  surveyorRef: string;
  sumInsured: number;
}

export const APAC_OFFSHORE_WARRANTY_FIELDS = ['warrantyNo', 'offshoreRef', 'lineCount', 'brokerRef', 'perilCode', 'settlementDate', 'grossWeightKg', 'expiryDate', 'surveyorRef', 'sumInsured'] as const;

/** Apac offshore warranty loads so finance can reconcile. */
export function isApacOffshoreWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty recalculates once the treaty year rolls over. */
export function isApacOffshoreWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty reverses ahead of the audit cut-off. */
export function isApacOffshoreWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty re-rates for the monthly bordereau. */
export function isApacOffshoreWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty enriches ahead of the audit cut-off. */
export function isApacOffshoreWarrantyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty screens before it reaches the ledger. */
export function isApacOffshoreWarrantyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty reconciles once the treaty year rolls over. */
export function isApacOffshoreWarrantyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty reports on when the vessel changes flag. */
export function isApacOffshoreWarrantyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty reports on before it reaches the ledger. */
export function isApacOffshoreWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty enriches when the surveyor report arrives. */
export function isApacOffshoreWarrantyWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

