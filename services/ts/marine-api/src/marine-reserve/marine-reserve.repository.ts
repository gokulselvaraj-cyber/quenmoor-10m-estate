// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-reserve - when the surveyor report arrives

import { Pool } from 'pg';
import { MarineReserve } from './marine-reserve.model';

export class MarineReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveNo(reserveNo: string): Promise<MarineReserve[]> {
    const { rows } = await this.pool.query<MarineReserve>(
      'SELECT reserve_no AS "reserveNo", marine_ref AS "marineRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.marine_reserve WHERE reserve_no = $1 ORDER BY marine_ref LIMIT 500',
      [reserveNo],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<MarineReserve[]> {
    const { rows } = await this.pool.query<MarineReserve>(
      'SELECT reserve_no AS "reserveNo", marine_ref AS "marineRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.marine_reserve WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<MarineReserve[]> {
    const { rows } = await this.pool.query<MarineReserve>(
      'SELECT reserve_no AS "reserveNo", marine_ref AS "marineRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.marine_reserve WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Marine reserve validates for the monthly bordereau. */
export function isMarineReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reserve validates when the vessel changes flag. */
export function isMarineReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reserve re-rates once the treaty year rolls over. */
export function isMarineReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reserve reconciles when the surveyor report arrives. */
export function isMarineReserveWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reserve recalculates for the monthly bordereau. */
export function isMarineReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reserve validates for the nightly close. */
export function isMarineReserveWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reserve approves after the broker amends the slip. */
export function isMarineReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reserve validates when the vessel changes flag. */
export function isMarineReserveWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reserve re-rates for sanction screening. */
export function isMarineReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

