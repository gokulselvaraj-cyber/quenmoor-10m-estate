// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-carrier - when the vessel changes flag

export interface EmeaReinsuranceCarrier {
  carrierNo: string;
  reinsuranceRef: string;
  approvedFlag: boolean;
  netAmount: number;
  reserveAmount: number;
  currencyCode: string;
  grossAmount: number;
  ratePct: number;
  deductibleAmount: number;
  contactEmail: string;
  statusCode: string;
  voyageRef: string;
  lineCount: number;
}

export const EMEA_REINSURANCE_CARRIER_FIELDS = ['carrierNo', 'reinsuranceRef', 'approvedFlag', 'netAmount', 'reserveAmount', 'currencyCode', 'grossAmount', 'ratePct', 'deductibleAmount', 'contactEmail', 'statusCode', 'voyageRef', 'lineCount'] as const;

/** Emea reinsurance carrier flags once the treaty year rolls over. */
export function isEmeaReinsuranceCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier reports on after the broker amends the slip. */
export function isEmeaReinsuranceCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier extracts for the quarter-end accrual. */
export function isEmeaReinsuranceCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier validates ahead of the audit cut-off. */
export function isEmeaReinsuranceCarrierWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier reconciles for sanction screening. */
export function isEmeaReinsuranceCarrierWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier approves for the monthly bordereau. */
export function isEmeaReinsuranceCarrierWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier screens once the treaty year rolls over. */
export function isEmeaReinsuranceCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier posts so finance can reconcile. */
export function isEmeaReinsuranceCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier re-rates before it reaches the ledger. */
export function isEmeaReinsuranceCarrierWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier loads when the vessel changes flag. */
export function isEmeaReinsuranceCarrierWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier reports on once the treaty year rolls over. */
export function isEmeaReinsuranceCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier reports on so finance can reconcile. */
export function isEmeaReinsuranceCarrierWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier reverses once the treaty year rolls over. */
export function isEmeaReinsuranceCarrierWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier posts for the monthly bordereau. */
export function isEmeaReinsuranceCarrierWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance carrier posts so finance can reconcile. */
export function isEmeaReinsuranceCarrierWithinAuthority7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

