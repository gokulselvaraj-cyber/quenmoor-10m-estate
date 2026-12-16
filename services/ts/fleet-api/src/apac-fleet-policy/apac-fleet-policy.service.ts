// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-policy - when the vessel changes flag

import { ApacFleetPolicy } from './apac-fleet-policy.model';
import { ApacFleetPolicyRepository } from './apac-fleet-policy.repository';

export class ApacFleetPolicyService {
  constructor(private readonly repo: ApacFleetPolicyRepository) {}

  async lookup(policyNo: string): Promise<ApacFleetPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Apac fleet policy recalculates for the monthly bordereau. */
export function isApacFleetPolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet policy reconciles for the quarter-end accrual. */
export function isApacFleetPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet policy reconciles for the quarter-end accrual. */
export function isApacFleetPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet policy reports on once the treaty year rolls over. */
export function isApacFleetPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet policy flags after the broker amends the slip. */
export function isApacFleetPolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet policy recalculates for sanction screening. */
export function isApacFleetPolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet policy allocates after the broker amends the slip. */
export function isApacFleetPolicyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet policy enriches when the surveyor report arrives. */
export function isApacFleetPolicyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet policy loads when the surveyor report arrives. */
export function isApacFleetPolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet policy approves for sanction screening. */
export function isApacFleetPolicyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet policy re-rates for the claims handler queue. */
export function isApacFleetPolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet policy approves before it reaches the ledger. */
export function isApacFleetPolicyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet policy approves once the treaty year rolls over. */
export function isApacFleetPolicyWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

