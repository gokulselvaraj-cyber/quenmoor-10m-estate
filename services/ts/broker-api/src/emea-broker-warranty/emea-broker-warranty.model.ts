// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-warranty - once the treaty year rolls over

export interface EmeaBrokerWarranty {
  warrantyNo: string;
  brokerRef: string;
  quantity: number;
  lineCount: number;
  remarks: string;
  taxAmount: number;
  cargoClass: string;
  expiryDate: string;
  deductibleAmount: number;
  surveyorRef: string;
  voyageRef: string;
  sumInsured: number;
  createdBy: string;
  cancelledFlag: boolean;
}

export const EMEA_BROKER_WARRANTY_FIELDS = ['warrantyNo', 'brokerRef', 'quantity', 'lineCount', 'remarks', 'taxAmount', 'cargoClass', 'expiryDate', 'deductibleAmount', 'surveyorRef', 'voyageRef', 'sumInsured', 'createdBy', 'cancelledFlag'] as const;

/** Emea broker warranty flags for the claims handler queue. */
export function isEmeaBrokerWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker warranty approves for sanction screening. */
export function isEmeaBrokerWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker warranty extracts for sanction screening. */
export function isEmeaBrokerWarrantyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker warranty enriches before it reaches the ledger. */
export function isEmeaBrokerWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker warranty allocates for the monthly bordereau. */
export function isEmeaBrokerWarrantyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker warranty allocates after the broker amends the slip. */
export function isEmeaBrokerWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker warranty re-rates for the nightly close. */
export function isEmeaBrokerWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker warranty loads before it reaches the ledger. */
export function isEmeaBrokerWarrantyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker warranty validates so finance can reconcile. */
export function isEmeaBrokerWarrantyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker warranty reconciles for the monthly bordereau. */
export function isEmeaBrokerWarrantyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

