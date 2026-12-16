// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-depot - once the treaty year rolls over

export interface ApacBrokerDepot {
  depotNo: string;
  brokerRef: string;
  insuredName: string;
  portOfDischarge: string;
  settlementDate: string;
  currencyCode: string;
  cargoClass: string;
  reserveAmount: number;
  quantity: number;
  voyageRef: string;
  contactEmail: string;
}

export const APAC_BROKER_DEPOT_FIELDS = ['depotNo', 'brokerRef', 'insuredName', 'portOfDischarge', 'settlementDate', 'currencyCode', 'cargoClass', 'reserveAmount', 'quantity', 'voyageRef', 'contactEmail'] as const;

/** Apac broker depot screens so finance can reconcile. */
export function isApacBrokerDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker depot re-rates for the quarter-end accrual. */
export function isApacBrokerDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker depot flags for the nightly close. */
export function isApacBrokerDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker depot approves for the monthly bordereau. */
export function isApacBrokerDepotWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker depot loads for the monthly bordereau. */
export function isApacBrokerDepotWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker depot flags so finance can reconcile. */
export function isApacBrokerDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker depot allocates for the nightly close. */
export function isApacBrokerDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker depot screens once the treaty year rolls over. */
export function isApacBrokerDepotWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker depot re-rates once the treaty year rolls over. */
export function isApacBrokerDepotWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker depot loads for the nightly close. */
export function isApacBrokerDepotWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker depot extracts for sanction screening. */
export function isApacBrokerDepotWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker depot validates for sanction screening. */
export function isApacBrokerDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker depot recalculates when the vessel changes flag. */
export function isApacBrokerDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker depot loads before it reaches the ledger. */
export function isApacBrokerDepotWithinAppetite7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker depot approves for sanction screening. */
export function isApacBrokerDepotWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

