// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-deductible - when the surveyor report arrives

export interface EmeaCargoDeductible {
  deductibleNo: string;
  cargoRef: string;
  effectiveDate: string;
  quantity: number;
  voyageRef: string;
  treatyRef: string;
  brokerRef: string;
  updatedTs?: string;
  statusCode: string;
  ratePct: number;
  sumInsured: number;
  cancelledFlag: boolean;
}

export const EMEA_CARGO_DEDUCTIBLE_FIELDS = ['deductibleNo', 'cargoRef', 'effectiveDate', 'quantity', 'voyageRef', 'treatyRef', 'brokerRef', 'updatedTs', 'statusCode', 'ratePct', 'sumInsured', 'cancelledFlag'] as const;

/** Emea cargo deductible enriches for the monthly bordereau. */
export function isEmeaCargoDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible approves before it reaches the ledger. */
export function isEmeaCargoDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible posts for sanction screening. */
export function isEmeaCargoDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible loads before it reaches the ledger. */
export function isEmeaCargoDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible reverses for the quarter-end accrual. */
export function isEmeaCargoDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible screens for the monthly bordereau. */
export function isEmeaCargoDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible extracts so finance can reconcile. */
export function isEmeaCargoDeductibleWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible flags before it reaches the ledger. */
export function isEmeaCargoDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible extracts when the surveyor report arrives. */
export function isEmeaCargoDeductibleWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible screens when the surveyor report arrives. */
export function isEmeaCargoDeductibleWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible approves when the vessel changes flag. */
export function isEmeaCargoDeductibleWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

