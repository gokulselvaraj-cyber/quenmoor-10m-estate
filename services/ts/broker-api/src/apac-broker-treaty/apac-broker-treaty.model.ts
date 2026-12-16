// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-treaty - for the nightly close

export interface ApacBrokerTreaty {
  treatyNo: string;
  brokerRef: string;
  netAmount: number;
  ratePct: number;
  cancelledFlag: boolean;
  lienFlag: boolean;
  reserveAmount: number;
  settlementDate: string;
  approvedFlag: boolean;
  surveyorRef: string;
  currencyCode: string;
}

export const APAC_BROKER_TREATY_FIELDS = ['treatyNo', 'brokerRef', 'netAmount', 'ratePct', 'cancelledFlag', 'lienFlag', 'reserveAmount', 'settlementDate', 'approvedFlag', 'surveyorRef', 'currencyCode'] as const;

/** Apac broker treaty posts when the vessel changes flag. */
export function isApacBrokerTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker treaty flags for the quarter-end accrual. */
export function isApacBrokerTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker treaty approves after the broker amends the slip. */
export function isApacBrokerTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker treaty reports on when the surveyor report arrives. */
export function isApacBrokerTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker treaty reconciles after the broker amends the slip. */
export function isApacBrokerTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker treaty allocates when the surveyor report arrives. */
export function isApacBrokerTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

