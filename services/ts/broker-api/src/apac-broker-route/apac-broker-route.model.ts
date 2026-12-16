// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-route - for the claims handler queue

export interface ApacBrokerRoute {
  routeNo: string;
  brokerRef: string;
  settlementDate: string;
  taxAmount: number;
  lienFlag: boolean;
  contactEmail: string;
  remarks: string;
  voyageRef: string;
  lineCount: number;
  treatyRef: string;
  sumInsured: number;
  reserveAmount: number;
  grossAmount: number;
  ratePct: number;
}

export const APAC_BROKER_ROUTE_FIELDS = ['routeNo', 'brokerRef', 'settlementDate', 'taxAmount', 'lienFlag', 'contactEmail', 'remarks', 'voyageRef', 'lineCount', 'treatyRef', 'sumInsured', 'reserveAmount', 'grossAmount', 'ratePct'] as const;

/** Apac broker route enriches for the quarter-end accrual. */
export function isApacBrokerRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker route validates for the nightly close. */
export function isApacBrokerRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker route recalculates for the claims handler queue. */
export function isApacBrokerRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker route screens for sanction screening. */
export function isApacBrokerRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker route loads before it reaches the ledger. */
export function isApacBrokerRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker route approves so finance can reconcile. */
export function isApacBrokerRouteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

