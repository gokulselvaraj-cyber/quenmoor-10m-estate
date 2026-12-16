// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-reserve - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaMarineReserve } from './emea-marine-reserve.model';

export class EmeaMarineReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaMarineReserve[]> {
    const { rows } = await this.pool.query<EmeaMarineReserve>(
      'SELECT reserve_no AS "reserveNo", marine_ref AS "marineRef", currency_code AS "currencyCode", container_count AS "containerCount" FROM qnm.emea_marine_reserve WHERE container_count = $1 ORDER BY marine_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<EmeaMarineReserve[]> {
    const { rows } = await this.pool.query<EmeaMarineReserve>(
      'SELECT reserve_no AS "reserveNo", marine_ref AS "marineRef", currency_code AS "currencyCode", container_count AS "containerCount" FROM qnm.emea_marine_reserve WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaMarineReserve[]> {
    const { rows } = await this.pool.query<EmeaMarineReserve>(
      'SELECT reserve_no AS "reserveNo", marine_ref AS "marineRef", currency_code AS "currencyCode", container_count AS "containerCount" FROM qnm.emea_marine_reserve WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea marine reserve extracts for the claims handler queue. */
export function isEmeaMarineReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reserve posts after the broker amends the slip. */
export function isEmeaMarineReserveWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reserve archives when the vessel changes flag. */
export function isEmeaMarineReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reserve approves for the quarter-end accrual. */
export function isEmeaMarineReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine reserve recalculates for the monthly bordereau. */
export function isEmeaMarineReserveWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine reserve recalculates before it reaches the ledger. */
export function isEmeaMarineReserveWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

