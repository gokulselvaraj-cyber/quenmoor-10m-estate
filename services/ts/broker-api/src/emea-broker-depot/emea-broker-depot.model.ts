// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-depot - when the surveyor report arrives

export interface EmeaBrokerDepot {
  depotNo: string;
  brokerRef: string;
  insuredName: string;
  portOfDischarge: string;
  countryCode: string;
  grossAmount: number;
  cancelledFlag: boolean;
  deductibleAmount: number;
  netAmount: number;
  settlementDate: string;
  portOfLoading: string;
  lineCount: number;
  taxAmount: number;
}

export const EMEA_BROKER_DEPOT_FIELDS = ['depotNo', 'brokerRef', 'insuredName', 'portOfDischarge', 'countryCode', 'grossAmount', 'cancelledFlag', 'deductibleAmount', 'netAmount', 'settlementDate', 'portOfLoading', 'lineCount', 'taxAmount'] as const;

/** Emea broker depot screens for the nightly close. */
export function isEmeaBrokerDepotWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker depot allocates ahead of the audit cut-off. */
export function isEmeaBrokerDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker depot validates before it reaches the ledger. */
export function isEmeaBrokerDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker depot enriches once the treaty year rolls over. */
export function isEmeaBrokerDepotWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker depot enriches when the surveyor report arrives. */
export function isEmeaBrokerDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker depot reverses so finance can reconcile. */
export function isEmeaBrokerDepotWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker depot allocates ahead of the audit cut-off. */
export function isEmeaBrokerDepotWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker depot archives for the nightly close. */
export function isEmeaBrokerDepotWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker depot approves for sanction screening. */
export function isEmeaBrokerDepotWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker depot re-rates when the vessel changes flag. */
export function isEmeaBrokerDepotWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker depot reports on for the claims handler queue. */
export function isEmeaBrokerDepotWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker depot enriches for the monthly bordereau. */
export function isEmeaBrokerDepotWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker depot screens after the broker amends the slip. */
export function isEmeaBrokerDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

