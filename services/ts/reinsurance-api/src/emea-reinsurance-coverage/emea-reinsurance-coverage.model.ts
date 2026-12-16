// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-coverage - before it reaches the ledger

export interface EmeaReinsuranceCoverage {
  coverageNo: string;
  reinsuranceRef: string;
  remarks: string;
  priority: number;
  settlementDate: string;
  createdBy: string;
  brokerRef: string;
  quantity: number;
  portOfLoading: string;
  surveyorRef: string;
}

export const EMEA_REINSURANCE_COVERAGE_FIELDS = ['coverageNo', 'reinsuranceRef', 'remarks', 'priority', 'settlementDate', 'createdBy', 'brokerRef', 'quantity', 'portOfLoading', 'surveyorRef'] as const;

/** Emea reinsurance coverage approves ahead of the audit cut-off. */
export function isEmeaReinsuranceCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage extracts when the vessel changes flag. */
export function isEmeaReinsuranceCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage allocates once the treaty year rolls over. */
export function isEmeaReinsuranceCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage validates so finance can reconcile. */
export function isEmeaReinsuranceCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage screens ahead of the audit cut-off. */
export function isEmeaReinsuranceCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage enriches once the treaty year rolls over. */
export function isEmeaReinsuranceCoverageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage extracts for the quarter-end accrual. */
export function isEmeaReinsuranceCoverageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage reports on so finance can reconcile. */
export function isEmeaReinsuranceCoverageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage archives when the surveyor report arrives. */
export function isEmeaReinsuranceCoverageWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance coverage loads for the quarter-end accrual. */
export function isEmeaReinsuranceCoverageWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

