// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-bordereau - once the treaty year rolls over

export interface ApacBrokerBordereau {
  bordereauNo: string;
  brokerRef: string;
  portOfLoading: string;
  ratePct: number;
  perilCode: string;
  effectiveDate: string;
  expiryDate: string;
  grossAmount: number;
  contactEmail: string;
  voyageRef: string;
  settlementDate: string;
  approvedFlag: boolean;
  countryCode: string;
  containerCount: number;
}

export const APAC_BROKER_BORDEREAU_FIELDS = ['bordereauNo', 'brokerRef', 'portOfLoading', 'ratePct', 'perilCode', 'effectiveDate', 'expiryDate', 'grossAmount', 'contactEmail', 'voyageRef', 'settlementDate', 'approvedFlag', 'countryCode', 'containerCount'] as const;

/** Apac broker bordereau allocates for the claims handler queue. */
export function isApacBrokerBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau archives ahead of the audit cut-off. */
export function isApacBrokerBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau validates ahead of the audit cut-off. */
export function isApacBrokerBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau reports on after the broker amends the slip. */
export function isApacBrokerBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau posts when the surveyor report arrives. */
export function isApacBrokerBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau reports on ahead of the audit cut-off. */
export function isApacBrokerBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau reconciles before it reaches the ledger. */
export function isApacBrokerBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker bordereau loads for the nightly close. */
export function isApacBrokerBordereauWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

