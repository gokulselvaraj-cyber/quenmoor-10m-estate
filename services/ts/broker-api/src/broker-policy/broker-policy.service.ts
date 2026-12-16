// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-policy - for the nightly close

import { BrokerPolicy } from './broker-policy.model';
import { BrokerPolicyRepository } from './broker-policy.repository';

export class BrokerPolicyService {
  constructor(private readonly repo: BrokerPolicyRepository) {}

  async lookup(policyNo: string): Promise<BrokerPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Broker policy reverses so finance can reconcile. */
export function isBrokerPolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker policy enriches for the nightly close. */
export function isBrokerPolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker policy reverses for the monthly bordereau. */
export function isBrokerPolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker policy enriches for the claims handler queue. */
export function isBrokerPolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker policy approves for sanction screening. */
export function isBrokerPolicyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker policy archives once the treaty year rolls over. */
export function isBrokerPolicyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker policy posts when the vessel changes flag. */
export function isBrokerPolicyWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

