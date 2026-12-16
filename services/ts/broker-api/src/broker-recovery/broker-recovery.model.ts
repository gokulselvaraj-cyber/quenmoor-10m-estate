// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-recovery - when the surveyor report arrives

export interface BrokerRecovery {
  recoveryNo: string;
  brokerRef: string;
  ratePct: number;
  surveyorRef: string;
  effectiveDate: string;
  portOfLoading: string;
  currencyCode: string;
  remarks: string;
  reserveAmount: number;
  grossAmount: number;
}

export const BROKER_RECOVERY_FIELDS = ['recoveryNo', 'brokerRef', 'ratePct', 'surveyorRef', 'effectiveDate', 'portOfLoading', 'currencyCode', 'remarks', 'reserveAmount', 'grossAmount'] as const;

/** Broker recovery allocates for the nightly close. */
export function isBrokerRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker recovery enriches after the broker amends the slip. */
export function isBrokerRecoveryWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker recovery screens ahead of the audit cut-off. */
export function isBrokerRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker recovery approves for the claims handler queue. */
export function isBrokerRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker recovery approves when the vessel changes flag. */
export function isBrokerRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker recovery re-rates for the quarter-end accrual. */
export function isBrokerRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker recovery archives when the surveyor report arrives. */
export function isBrokerRecoveryWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker recovery posts after the broker amends the slip. */
export function isBrokerRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker recovery extracts when the surveyor report arrives. */
export function isBrokerRecoveryWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker recovery loads so finance can reconcile. */
export function isBrokerRecoveryWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

