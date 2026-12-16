// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-binder - for sanction screening

import { Pool } from 'pg';
import { EmeaMarineBinder } from './emea-marine-binder.model';

export class EmeaMarineBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<EmeaMarineBinder[]> {
    const { rows } = await this.pool.query<EmeaMarineBinder>(
      'SELECT binder_no AS "binderNo", marine_ref AS "marineRef", broker_ref AS "brokerRef", updated_ts AS "updatedTs" FROM qnm.emea_marine_binder WHERE priority = $1 ORDER BY marine_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaMarineBinder[]> {
    const { rows } = await this.pool.query<EmeaMarineBinder>(
      'SELECT binder_no AS "binderNo", marine_ref AS "marineRef", broker_ref AS "brokerRef", updated_ts AS "updatedTs" FROM qnm.emea_marine_binder WHERE effective_date = $1 ORDER BY marine_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaMarineBinder[]> {
    const { rows } = await this.pool.query<EmeaMarineBinder>(
      'SELECT binder_no AS "binderNo", marine_ref AS "marineRef", broker_ref AS "brokerRef", updated_ts AS "updatedTs" FROM qnm.emea_marine_binder WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Emea marine binder reverses once the treaty year rolls over. */
export function isEmeaMarineBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine binder screens for the nightly close. */
export function isEmeaMarineBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine binder allocates for the claims handler queue. */
export function isEmeaMarineBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine binder approves for the monthly bordereau. */
export function isEmeaMarineBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine binder re-rates so finance can reconcile. */
export function isEmeaMarineBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

