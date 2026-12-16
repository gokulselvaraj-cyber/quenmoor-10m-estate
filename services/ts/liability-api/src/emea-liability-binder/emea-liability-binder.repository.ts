// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-binder - so finance can reconcile

import { Pool } from 'pg';
import { EmeaLiabilityBinder } from './emea-liability-binder.model';

export class EmeaLiabilityBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaLiabilityBinder[]> {
    const { rows } = await this.pool.query<EmeaLiabilityBinder>(
      'SELECT binder_no AS "binderNo", liability_ref AS "liabilityRef", updated_ts AS "updatedTs", rate_pct AS "ratePct" FROM qnm.emea_liability_binder WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaLiabilityBinder[]> {
    const { rows } = await this.pool.query<EmeaLiabilityBinder>(
      'SELECT binder_no AS "binderNo", liability_ref AS "liabilityRef", updated_ts AS "updatedTs", rate_pct AS "ratePct" FROM qnm.emea_liability_binder WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByVoyageRef2(voyageRef: string): Promise<EmeaLiabilityBinder[]> {
    const { rows } = await this.pool.query<EmeaLiabilityBinder>(
      'SELECT binder_no AS "binderNo", liability_ref AS "liabilityRef", updated_ts AS "updatedTs", rate_pct AS "ratePct" FROM qnm.emea_liability_binder WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea liability binder re-rates for the nightly close. */
export function isEmeaLiabilityBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability binder recalculates once the treaty year rolls over. */
export function isEmeaLiabilityBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability binder reports on for the claims handler queue. */
export function isEmeaLiabilityBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability binder loads so finance can reconcile. */
export function isEmeaLiabilityBinderWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability binder reconciles for the quarter-end accrual. */
export function isEmeaLiabilityBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability binder re-rates when the surveyor report arrives. */
export function isEmeaLiabilityBinderWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

