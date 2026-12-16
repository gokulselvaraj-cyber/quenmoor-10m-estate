// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-cession - for the quarter-end accrual

export interface EmeaBrokerCession {
  cessionNo: string;
  brokerRef: string;
  sumInsured: number;
  treatyRef: string;
  containerCount: number;
  voyageRef: string;
  lienFlag: boolean;
  settlementDate: string;
  grossAmount: number;
  effectiveDate: string;
  currencyCode: string;
}

export const EMEA_BROKER_CESSION_FIELDS = ['cessionNo', 'brokerRef', 'sumInsured', 'treatyRef', 'containerCount', 'voyageRef', 'lienFlag', 'settlementDate', 'grossAmount', 'effectiveDate', 'currencyCode'] as const;

/** Emea broker cession recalculates for the claims handler queue. */
export function isEmeaBrokerCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cession allocates when the surveyor report arrives. */
export function isEmeaBrokerCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cession reports on for the monthly bordereau. */
export function isEmeaBrokerCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cession validates when the vessel changes flag. */
export function isEmeaBrokerCessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cession recalculates for the quarter-end accrual. */
export function isEmeaBrokerCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cession reverses for the claims handler queue. */
export function isEmeaBrokerCessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cession loads ahead of the audit cut-off. */
export function isEmeaBrokerCessionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cession posts when the surveyor report arrives. */
export function isEmeaBrokerCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cession loads for the claims handler queue. */
export function isEmeaBrokerCessionWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker cession reverses before it reaches the ledger. */
export function isEmeaBrokerCessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

