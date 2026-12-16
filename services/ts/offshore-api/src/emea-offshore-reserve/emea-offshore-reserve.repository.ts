// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-reserve - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaOffshoreReserve } from './emea-offshore-reserve.model';

export class EmeaOffshoreReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveNo(reserveNo: string): Promise<EmeaOffshoreReserve[]> {
    const { rows } = await this.pool.query<EmeaOffshoreReserve>(
      'SELECT reserve_no AS "reserveNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.emea_offshore_reserve WHERE reserve_no = $1 ORDER BY offshore_ref LIMIT 500',
      [reserveNo],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaOffshoreReserve[]> {
    const { rows } = await this.pool.query<EmeaOffshoreReserve>(
      'SELECT reserve_no AS "reserveNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.emea_offshore_reserve WHERE created_by = $1 ORDER BY offshore_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaOffshoreReserve[]> {
    const { rows } = await this.pool.query<EmeaOffshoreReserve>(
      'SELECT reserve_no AS "reserveNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.emea_offshore_reserve WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Emea offshore reserve flags before it reaches the ledger. */
export function isEmeaOffshoreReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore reserve archives once the treaty year rolls over. */
export function isEmeaOffshoreReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore reserve reports on for the claims handler queue. */
export function isEmeaOffshoreReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

