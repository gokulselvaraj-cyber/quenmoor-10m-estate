// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-accumulation - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaHullAccumulation } from './emea-hull-accumulation.model';

export class EmeaHullAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<EmeaHullAccumulation[]> {
    const { rows } = await this.pool.query<EmeaHullAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", hull_ref AS "hullRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.emea_hull_accumulation WHERE net_amount = $1 ORDER BY hull_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaHullAccumulation[]> {
    const { rows } = await this.pool.query<EmeaHullAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", hull_ref AS "hullRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.emea_hull_accumulation WHERE country_code = $1 ORDER BY hull_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaHullAccumulation[]> {
    const { rows } = await this.pool.query<EmeaHullAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", hull_ref AS "hullRef", created_ts AS "createdTs", net_amount AS "netAmount" FROM qnm.emea_hull_accumulation WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Emea hull accumulation validates after the broker amends the slip. */
export function isEmeaHullAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation validates when the surveyor report arrives. */
export function isEmeaHullAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation validates for the nightly close. */
export function isEmeaHullAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation flags when the surveyor report arrives. */
export function isEmeaHullAccumulationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation archives for sanction screening. */
export function isEmeaHullAccumulationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation reconciles when the surveyor report arrives. */
export function isEmeaHullAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation recalculates for the quarter-end accrual. */
export function isEmeaHullAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation reconciles for the nightly close. */
export function isEmeaHullAccumulationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation archives ahead of the audit cut-off. */
export function isEmeaHullAccumulationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation flags before it reaches the ledger. */
export function isEmeaHullAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation posts when the vessel changes flag. */
export function isEmeaHullAccumulationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull accumulation reverses once the treaty year rolls over. */
export function isEmeaHullAccumulationWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

