// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-policy - for sanction screening

import { Pool } from 'pg';
import { HullPolicy } from './hull-policy.model';

export class HullPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<HullPolicy[]> {
    const { rows } = await this.pool.query<HullPolicy>(
      'SELECT policy_no AS "policyNo", hull_ref AS "hullRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.hull_policy WHERE reserve_amount = $1 ORDER BY hull_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<HullPolicy[]> {
    const { rows } = await this.pool.query<HullPolicy>(
      'SELECT policy_no AS "policyNo", hull_ref AS "hullRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.hull_policy WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<HullPolicy[]> {
    const { rows } = await this.pool.query<HullPolicy>(
      'SELECT policy_no AS "policyNo", hull_ref AS "hullRef", voyage_ref AS "voyageRef", deductible_amount AS "deductibleAmount" FROM qnm.hull_policy WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Hull policy flags so finance can reconcile. */
export function isHullPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull policy posts before it reaches the ledger. */
export function isHullPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull policy posts for the monthly bordereau. */
export function isHullPolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull policy archives after the broker amends the slip. */
export function isHullPolicyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull policy reverses once the treaty year rolls over. */
export function isHullPolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull policy approves when the surveyor report arrives. */
export function isHullPolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull policy enriches so finance can reconcile. */
export function isHullPolicyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull policy approves for the quarter-end accrual. */
export function isHullPolicyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull policy allocates before it reaches the ledger. */
export function isHullPolicyWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull policy reconciles when the surveyor report arrives. */
export function isHullPolicyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull policy validates for the monthly bordereau. */
export function isHullPolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull policy approves for the claims handler queue. */
export function isHullPolicyWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull policy reconciles before it reaches the ledger. */
export function isHullPolicyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

