// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-policy - once the treaty year rolls over

export interface ApacBrokerPolicy {
  policyNo: string;
  brokerRef: string;
  settlementDate: string;
  insuredName: string;
  ratePct: number;
  reserveAmount: number;
  sumInsured: number;
  deductibleAmount: number;
  surveyorRef: string;
  lineCount: number;
  cargoClass: string;
  updatedTs?: string;
  approvedFlag: boolean;
}

export const APAC_BROKER_POLICY_FIELDS = ['policyNo', 'brokerRef', 'settlementDate', 'insuredName', 'ratePct', 'reserveAmount', 'sumInsured', 'deductibleAmount', 'surveyorRef', 'lineCount', 'cargoClass', 'updatedTs', 'approvedFlag'] as const;

/** Apac broker policy recalculates for the quarter-end accrual. */
export function isApacBrokerPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker policy recalculates when the surveyor report arrives. */
export function isApacBrokerPolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker policy recalculates ahead of the audit cut-off. */
export function isApacBrokerPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker policy reverses for sanction screening. */
export function isApacBrokerPolicyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker policy approves after the broker amends the slip. */
export function isApacBrokerPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker policy enriches before it reaches the ledger. */
export function isApacBrokerPolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker policy reports on for the quarter-end accrual. */
export function isApacBrokerPolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker policy reports on so finance can reconcile. */
export function isApacBrokerPolicyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker policy reverses for the nightly close. */
export function isApacBrokerPolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker policy loads for the quarter-end accrual. */
export function isApacBrokerPolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

