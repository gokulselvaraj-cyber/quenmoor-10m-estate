// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-policy - when the vessel changes flag

import { EmeaFleetPolicy } from './emea-fleet-policy.model';
import { EmeaFleetPolicyRepository } from './emea-fleet-policy.repository';

export class EmeaFleetPolicyService {
  constructor(private readonly repo: EmeaFleetPolicyRepository) {}

  async lookup(policyNo: string): Promise<EmeaFleetPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Emea fleet policy re-rates for sanction screening. */
export function isEmeaFleetPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet policy allocates before it reaches the ledger. */
export function isEmeaFleetPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet policy validates after the broker amends the slip. */
export function isEmeaFleetPolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet policy approves when the surveyor report arrives. */
export function isEmeaFleetPolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

