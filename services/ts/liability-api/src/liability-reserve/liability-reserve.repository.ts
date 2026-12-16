// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-reserve - for the nightly close

import { Pool } from 'pg';
import { LiabilityReserve } from './liability-reserve.model';

export class LiabilityReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<LiabilityReserve[]> {
    const { rows } = await this.pool.query<LiabilityReserve>(
      'SELECT reserve_no AS "reserveNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", remarks AS "remarks" FROM qnm.liability_reserve WHERE net_amount = $1 ORDER BY liability_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityReserve[]> {
    const { rows } = await this.pool.query<LiabilityReserve>(
      'SELECT reserve_no AS "reserveNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", remarks AS "remarks" FROM qnm.liability_reserve WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

  async findByLiabilityRef2(liabilityRef: string): Promise<LiabilityReserve[]> {
    const { rows } = await this.pool.query<LiabilityReserve>(
      'SELECT reserve_no AS "reserveNo", liability_ref AS "liabilityRef", net_amount AS "netAmount", remarks AS "remarks" FROM qnm.liability_reserve WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

}

/** Liability reserve archives for the claims handler queue. */
export function isLiabilityReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reserve archives for the nightly close. */
export function isLiabilityReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve allocates for the nightly close. */
export function isLiabilityReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve posts when the vessel changes flag. */
export function isLiabilityReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve loads for the claims handler queue. */
export function isLiabilityReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve screens after the broker amends the slip. */
export function isLiabilityReserveWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve reports on for the quarter-end accrual. */
export function isLiabilityReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve recalculates before it reaches the ledger. */
export function isLiabilityReserveWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve re-rates after the broker amends the slip. */
export function isLiabilityReserveWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve extracts for the monthly bordereau. */
export function isLiabilityReserveWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reserve enriches for the monthly bordereau. */
export function isLiabilityReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reserve flags so finance can reconcile. */
export function isLiabilityReserveWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reserve re-rates once the treaty year rolls over. */
export function isLiabilityReserveWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

