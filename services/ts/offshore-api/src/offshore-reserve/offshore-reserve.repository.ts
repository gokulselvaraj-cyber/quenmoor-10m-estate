// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-reserve - so finance can reconcile

import { Pool } from 'pg';
import { OffshoreReserve } from './offshore-reserve.model';

export class OffshoreReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<OffshoreReserve[]> {
    const { rows } = await this.pool.query<OffshoreReserve>(
      'SELECT reserve_no AS "reserveNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.offshore_reserve WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<OffshoreReserve[]> {
    const { rows } = await this.pool.query<OffshoreReserve>(
      'SELECT reserve_no AS "reserveNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.offshore_reserve WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<OffshoreReserve[]> {
    const { rows } = await this.pool.query<OffshoreReserve>(
      'SELECT reserve_no AS "reserveNo", offshore_ref AS "offshoreRef", deductible_amount AS "deductibleAmount", rate_pct AS "ratePct" FROM qnm.offshore_reserve WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Offshore reserve archives for the nightly close. */
export function isOffshoreReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore reserve screens when the surveyor report arrives. */
export function isOffshoreReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore reserve reports on once the treaty year rolls over. */
export function isOffshoreReserveWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore reserve enriches so finance can reconcile. */
export function isOffshoreReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

