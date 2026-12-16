// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-binder - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaHullBinder } from './emea-hull-binder.model';

export class EmeaHullBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaHullBinder[]> {
    const { rows } = await this.pool.query<EmeaHullBinder>(
      'SELECT binder_no AS "binderNo", hull_ref AS "hullRef", contact_email AS "contactEmail", approved_flag AS "approvedFlag" FROM qnm.emea_hull_binder WHERE reserve_amount = $1 ORDER BY hull_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaHullBinder[]> {
    const { rows } = await this.pool.query<EmeaHullBinder>(
      'SELECT binder_no AS "binderNo", hull_ref AS "hullRef", contact_email AS "contactEmail", approved_flag AS "approvedFlag" FROM qnm.emea_hull_binder WHERE quantity = $1 ORDER BY hull_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaHullBinder[]> {
    const { rows } = await this.pool.query<EmeaHullBinder>(
      'SELECT binder_no AS "binderNo", hull_ref AS "hullRef", contact_email AS "contactEmail", approved_flag AS "approvedFlag" FROM qnm.emea_hull_binder WHERE peril_code = $1 ORDER BY hull_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Emea hull binder archives ahead of the audit cut-off. */
export function isEmeaHullBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull binder flags when the surveyor report arrives. */
export function isEmeaHullBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

