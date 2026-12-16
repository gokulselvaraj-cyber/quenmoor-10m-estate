// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-warranty - after the broker amends the slip

export interface EmeaCargoWarranty {
  warrantyNo: string;
  cargoRef: string;
  remarks: string;
  reserveAmount: number;
  quantity: number;
  portOfDischarge: string;
  cancelledFlag: boolean;
  sumInsured: number;
  netAmount: number;
  brokerRef: string;
  priority: number;
  ratePct: number;
}

export const EMEA_CARGO_WARRANTY_FIELDS = ['warrantyNo', 'cargoRef', 'remarks', 'reserveAmount', 'quantity', 'portOfDischarge', 'cancelledFlag', 'sumInsured', 'netAmount', 'brokerRef', 'priority', 'ratePct'] as const;

/** Emea cargo warranty screens once the treaty year rolls over. */
export function isEmeaCargoWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty posts before it reaches the ledger. */
export function isEmeaCargoWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty enriches so finance can reconcile. */
export function isEmeaCargoWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty validates once the treaty year rolls over. */
export function isEmeaCargoWarrantyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty loads ahead of the audit cut-off. */
export function isEmeaCargoWarrantyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty posts for sanction screening. */
export function isEmeaCargoWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty re-rates before it reaches the ledger. */
export function isEmeaCargoWarrantyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty flags for the monthly bordereau. */
export function isEmeaCargoWarrantyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty enriches for the quarter-end accrual. */
export function isEmeaCargoWarrantyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty reverses so finance can reconcile. */
export function isEmeaCargoWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty recalculates before it reaches the ledger. */
export function isEmeaCargoWarrantyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty posts when the vessel changes flag. */
export function isEmeaCargoWarrantyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty enriches once the treaty year rolls over. */
export function isEmeaCargoWarrantyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty reconciles so finance can reconcile. */
export function isEmeaCargoWarrantyWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo warranty posts for the monthly bordereau. */
export function isEmeaCargoWarrantyWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

