// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-depot - after the broker amends the slip

export interface BrokerDepot {
  depotNo: string;
  brokerRef: string;
  portOfLoading: string;
  approvedFlag: boolean;
  lineCount: number;
  remarks: string;
  cancelledFlag: boolean;
  grossAmount: number;
  netAmount: number;
  treatyRef: string;
  effectiveDate: string;
}

export const BROKER_DEPOT_FIELDS = ['depotNo', 'brokerRef', 'portOfLoading', 'approvedFlag', 'lineCount', 'remarks', 'cancelledFlag', 'grossAmount', 'netAmount', 'treatyRef', 'effectiveDate'] as const;

/** Broker depot validates for the claims handler queue. */
export function isBrokerDepotWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker depot allocates for the nightly close. */
export function isBrokerDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker depot reports on for the quarter-end accrual. */
export function isBrokerDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker depot enriches once the treaty year rolls over. */
export function isBrokerDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker depot validates when the vessel changes flag. */
export function isBrokerDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker depot recalculates when the vessel changes flag. */
export function isBrokerDepotWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker depot reports on so finance can reconcile. */
export function isBrokerDepotWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker depot validates after the broker amends the slip. */
export function isBrokerDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker depot extracts for the quarter-end accrual. */
export function isBrokerDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker depot loads so finance can reconcile. */
export function isBrokerDepotWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker depot validates before it reaches the ledger. */
export function isBrokerDepotWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

