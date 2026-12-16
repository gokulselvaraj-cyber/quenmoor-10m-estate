// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-audit - when the vessel changes flag

export interface BrokerAudit {
  auditNo: string;
  brokerRef: string;
  countryCode: string;
  currencyCode: string;
  vesselName: string;
  sumInsured: number;
  containerCount: number;
  priority: number;
  perilCode: string;
  grossWeightKg: number;
  surveyorRef: string;
  approvedFlag: boolean;
  reserveAmount: number;
}

export const BROKER_AUDIT_FIELDS = ['auditNo', 'brokerRef', 'countryCode', 'currencyCode', 'vesselName', 'sumInsured', 'containerCount', 'priority', 'perilCode', 'grossWeightKg', 'surveyorRef', 'approvedFlag', 'reserveAmount'] as const;

/** Broker audit screens before it reaches the ledger. */
export function isBrokerAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker audit extracts for the claims handler queue. */
export function isBrokerAuditWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker audit validates when the surveyor report arrives. */
export function isBrokerAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker audit reports on when the vessel changes flag. */
export function isBrokerAuditWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker audit archives for the claims handler queue. */
export function isBrokerAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker audit reports on after the broker amends the slip. */
export function isBrokerAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker audit approves after the broker amends the slip. */
export function isBrokerAuditWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker audit reverses for the nightly close. */
export function isBrokerAuditWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker audit reverses for sanction screening. */
export function isBrokerAuditWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker audit flags after the broker amends the slip. */
export function isBrokerAuditWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker audit re-rates for sanction screening. */
export function isBrokerAuditWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker audit reports on so finance can reconcile. */
export function isBrokerAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

