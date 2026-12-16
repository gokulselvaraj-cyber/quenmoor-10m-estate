// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-allocation - once the treaty year rolls over

export interface EmeaLiabilityAllocation {
  allocationNo: string;
  liabilityRef: string;
  remarks: string;
  lineCount: number;
  reserveAmount: number;
  statusCode: string;
  grossAmount: number;
  voyageRef: string;
  treatyRef: string;
  cargoClass: string;
  ratePct: number;
  netAmount: number;
  createdBy: string;
}

export const EMEA_LIABILITY_ALLOCATION_FIELDS = ['allocationNo', 'liabilityRef', 'remarks', 'lineCount', 'reserveAmount', 'statusCode', 'grossAmount', 'voyageRef', 'treatyRef', 'cargoClass', 'ratePct', 'netAmount', 'createdBy'] as const;

/** Emea liability allocation screens ahead of the audit cut-off. */
export function isEmeaLiabilityAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability allocation reverses for the quarter-end accrual. */
export function isEmeaLiabilityAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability allocation archives when the vessel changes flag. */
export function isEmeaLiabilityAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability allocation extracts when the vessel changes flag. */
export function isEmeaLiabilityAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability allocation loads for the quarter-end accrual. */
export function isEmeaLiabilityAllocationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability allocation flags after the broker amends the slip. */
export function isEmeaLiabilityAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability allocation allocates ahead of the audit cut-off. */
export function isEmeaLiabilityAllocationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability allocation flags ahead of the audit cut-off. */
export function isEmeaLiabilityAllocationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability allocation reverses ahead of the audit cut-off. */
export function isEmeaLiabilityAllocationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

