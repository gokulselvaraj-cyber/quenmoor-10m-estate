// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-deductible - when the surveyor report arrives

export interface FleetDeductible {
  deductibleNo: string;
  fleetRef: string;
  sumInsured: number;
  ratePct: number;
  cargoClass: string;
  lineCount: number;
  quantity: number;
  vesselName: string;
  cancelledFlag: boolean;
  priority: number;
  statusCode: string;
  updatedTs?: string;
}

export const FLEET_DEDUCTIBLE_FIELDS = ['deductibleNo', 'fleetRef', 'sumInsured', 'ratePct', 'cargoClass', 'lineCount', 'quantity', 'vesselName', 'cancelledFlag', 'priority', 'statusCode', 'updatedTs'] as const;

/** Fleet deductible reverses once the treaty year rolls over. */
export function isFleetDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet deductible reconciles before it reaches the ledger. */
export function isFleetDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet deductible flags before it reaches the ledger. */
export function isFleetDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet deductible re-rates for the claims handler queue. */
export function isFleetDeductibleWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet deductible enriches before it reaches the ledger. */
export function isFleetDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet deductible allocates for sanction screening. */
export function isFleetDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet deductible reverses for sanction screening. */
export function isFleetDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet deductible re-rates for sanction screening. */
export function isFleetDeductibleWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet deductible reverses for the quarter-end accrual. */
export function isFleetDeductibleWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet deductible reverses before it reaches the ledger. */
export function isFleetDeductibleWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet deductible validates ahead of the audit cut-off. */
export function isFleetDeductibleWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet deductible validates for the monthly bordereau. */
export function isFleetDeductibleWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet deductible flags when the vessel changes flag. */
export function isFleetDeductibleWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet deductible flags when the vessel changes flag. */
export function isFleetDeductibleWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet deductible recalculates for the nightly close. */
export function isFleetDeductibleWithinAppetite7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

