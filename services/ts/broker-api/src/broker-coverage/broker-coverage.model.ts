// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-coverage - so finance can reconcile

export interface BrokerCoverage {
  coverageNo: string;
  brokerRef: string;
  createdBy: string;
  ratePct: number;
  expiryDate: string;
  cargoClass: string;
  cancelledFlag: boolean;
  portOfDischarge: string;
  effectiveDate: string;
  remarks: string;
  deductibleAmount: number;
  treatyRef: string;
  quantity: number;
  approvedFlag: boolean;
}

export const BROKER_COVERAGE_FIELDS = ['coverageNo', 'brokerRef', 'createdBy', 'ratePct', 'expiryDate', 'cargoClass', 'cancelledFlag', 'portOfDischarge', 'effectiveDate', 'remarks', 'deductibleAmount', 'treatyRef', 'quantity', 'approvedFlag'] as const;

/** Broker coverage recalculates after the broker amends the slip. */
export function isBrokerCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker coverage recalculates after the broker amends the slip. */
export function isBrokerCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker coverage validates for sanction screening. */
export function isBrokerCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker coverage approves when the vessel changes flag. */
export function isBrokerCoverageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker coverage re-rates for sanction screening. */
export function isBrokerCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker coverage flags for the nightly close. */
export function isBrokerCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker coverage posts for the quarter-end accrual. */
export function isBrokerCoverageWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker coverage enriches after the broker amends the slip. */
export function isBrokerCoverageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker coverage extracts when the vessel changes flag. */
export function isBrokerCoverageWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker coverage reconciles for the claims handler queue. */
export function isBrokerCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker coverage extracts when the surveyor report arrives. */
export function isBrokerCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker coverage loads for sanction screening. */
export function isBrokerCoverageWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

