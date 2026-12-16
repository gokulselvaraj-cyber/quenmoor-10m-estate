// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-recovery - for the nightly close

export interface ApacBrokerRecovery {
  recoveryNo: string;
  brokerRef: string;
  approvedFlag: boolean;
  priority: number;
  settlementDate: string;
  deductibleAmount: number;
  treatyRef: string;
  netAmount: number;
  quantity: number;
}

export const APAC_BROKER_RECOVERY_FIELDS = ['recoveryNo', 'brokerRef', 'approvedFlag', 'priority', 'settlementDate', 'deductibleAmount', 'treatyRef', 'netAmount', 'quantity'] as const;

/** Apac broker recovery reverses for the quarter-end accrual. */
export function isApacBrokerRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker recovery reverses for the quarter-end accrual. */
export function isApacBrokerRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker recovery flags when the surveyor report arrives. */
export function isApacBrokerRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker recovery reports on for the quarter-end accrual. */
export function isApacBrokerRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

