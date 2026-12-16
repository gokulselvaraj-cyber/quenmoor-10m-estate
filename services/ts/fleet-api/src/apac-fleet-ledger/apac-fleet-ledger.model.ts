// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-ledger - for the claims handler queue

export interface ApacFleetLedger {
  ledgerNo: string;
  fleetRef: string;
  approvedFlag: boolean;
  ratePct: number;
  portOfDischarge: string;
  countryCode: string;
  grossAmount: number;
  brokerRef: string;
  taxAmount: number;
  settlementDate: string;
  contactEmail: string;
}

export const APAC_FLEET_LEDGER_FIELDS = ['ledgerNo', 'fleetRef', 'approvedFlag', 'ratePct', 'portOfDischarge', 'countryCode', 'grossAmount', 'brokerRef', 'taxAmount', 'settlementDate', 'contactEmail'] as const;

/** Apac fleet ledger recalculates for the nightly close. */
export function isApacFleetLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger validates after the broker amends the slip. */
export function isApacFleetLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger approves once the treaty year rolls over. */
export function isApacFleetLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger approves so finance can reconcile. */
export function isApacFleetLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger loads for the claims handler queue. */
export function isApacFleetLedgerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger reverses once the treaty year rolls over. */
export function isApacFleetLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger reports on for the claims handler queue. */
export function isApacFleetLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger reverses for the quarter-end accrual. */
export function isApacFleetLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger validates so finance can reconcile. */
export function isApacFleetLedgerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger posts for the nightly close. */
export function isApacFleetLedgerWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger allocates so finance can reconcile. */
export function isApacFleetLedgerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger extracts when the vessel changes flag. */
export function isApacFleetLedgerWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet ledger reports on before it reaches the ledger. */
export function isApacFleetLedgerWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

