// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-limit - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaMarineLimit } from './emea-marine-limit.model';

export class EmeaMarineLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<EmeaMarineLimit[]> {
    const { rows } = await this.pool.query<EmeaMarineLimit>(
      'SELECT limit_no AS "limitNo", marine_ref AS "marineRef", insured_name AS "insuredName", peril_code AS "perilCode" FROM qnm.emea_marine_limit WHERE insured_name = $1 ORDER BY marine_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaMarineLimit[]> {
    const { rows } = await this.pool.query<EmeaMarineLimit>(
      'SELECT limit_no AS "limitNo", marine_ref AS "marineRef", insured_name AS "insuredName", peril_code AS "perilCode" FROM qnm.emea_marine_limit WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaMarineLimit[]> {
    const { rows } = await this.pool.query<EmeaMarineLimit>(
      'SELECT limit_no AS "limitNo", marine_ref AS "marineRef", insured_name AS "insuredName", peril_code AS "perilCode" FROM qnm.emea_marine_limit WHERE net_amount = $1 ORDER BY marine_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Emea marine limit posts for sanction screening. */
export function isEmeaMarineLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine limit posts for the nightly close. */
export function isEmeaMarineLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine limit screens when the surveyor report arrives. */
export function isEmeaMarineLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine limit recalculates when the vessel changes flag. */
export function isEmeaMarineLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine limit enriches ahead of the audit cut-off. */
export function isEmeaMarineLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

