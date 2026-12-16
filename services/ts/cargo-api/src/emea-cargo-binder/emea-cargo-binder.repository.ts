// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-binder - for sanction screening

import { Pool } from 'pg';
import { EmeaCargoBinder } from './emea-cargo-binder.model';

export class EmeaCargoBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaCargoBinder[]> {
    const { rows } = await this.pool.query<EmeaCargoBinder>(
      'SELECT binder_no AS "binderNo", cargo_ref AS "cargoRef", settlement_date AS "settlementDate", cargo_class AS "cargoClass" FROM qnm.emea_cargo_binder WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaCargoBinder[]> {
    const { rows } = await this.pool.query<EmeaCargoBinder>(
      'SELECT binder_no AS "binderNo", cargo_ref AS "cargoRef", settlement_date AS "settlementDate", cargo_class AS "cargoClass" FROM qnm.emea_cargo_binder WHERE created_by = $1 ORDER BY cargo_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaCargoBinder[]> {
    const { rows } = await this.pool.query<EmeaCargoBinder>(
      'SELECT binder_no AS "binderNo", cargo_ref AS "cargoRef", settlement_date AS "settlementDate", cargo_class AS "cargoClass" FROM qnm.emea_cargo_binder WHERE cancelled_flag = $1 ORDER BY cargo_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea cargo binder reports on for the claims handler queue. */
export function isEmeaCargoBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo binder posts once the treaty year rolls over. */
export function isEmeaCargoBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo binder flags for the quarter-end accrual. */
export function isEmeaCargoBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

