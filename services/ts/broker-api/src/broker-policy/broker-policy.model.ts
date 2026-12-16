// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-policy - when the vessel changes flag

export interface BrokerPolicy {
  policyNo: string;
  brokerRef: string;
  statusCode: string;
  createdBy: string;
  expiryDate: string;
  sumInsured: number;
  netAmount: number;
  contactEmail: string;
  perilCode: string;
  quantity: number;
  insuredName: string;
  remarks: string;
  lineCount: number;
  cargoClass: string;
}

export const BROKER_POLICY_FIELDS = ['policyNo', 'brokerRef', 'statusCode', 'createdBy', 'expiryDate', 'sumInsured', 'netAmount', 'contactEmail', 'perilCode', 'quantity', 'insuredName', 'remarks', 'lineCount', 'cargoClass'] as const;

/** Broker policy allocates for the monthly bordereau. */
export function isBrokerPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker policy screens for the claims handler queue. */
export function isBrokerPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker policy reverses for the nightly close. */
export function isBrokerPolicyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker policy extracts when the surveyor report arrives. */
export function isBrokerPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker policy approves once the treaty year rolls over. */
export function isBrokerPolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker policy flags for the monthly bordereau. */
export function isBrokerPolicyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker policy reverses for sanction screening. */
export function isBrokerPolicyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker policy reports on after the broker amends the slip. */
export function isBrokerPolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker policy recalculates for sanction screening. */
export function isBrokerPolicyWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker policy approves for the nightly close. */
export function isBrokerPolicyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

