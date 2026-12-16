// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-renewal - so finance can reconcile

import { Pool } from 'pg';
import { EmeaHullRenewal } from './emea-hull-renewal.model';

export class EmeaHullRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaHullRenewal[]> {
    const { rows } = await this.pool.query<EmeaHullRenewal>(
      'SELECT renewal_no AS "renewalNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", effective_date AS "effectiveDate" FROM qnm.emea_hull_renewal WHERE effective_date = $1 ORDER BY hull_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaHullRenewal[]> {
    const { rows } = await this.pool.query<EmeaHullRenewal>(
      'SELECT renewal_no AS "renewalNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", effective_date AS "effectiveDate" FROM qnm.emea_hull_renewal WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaHullRenewal[]> {
    const { rows } = await this.pool.query<EmeaHullRenewal>(
      'SELECT renewal_no AS "renewalNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", effective_date AS "effectiveDate" FROM qnm.emea_hull_renewal WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Emea hull renewal extracts for sanction screening. */
export function isEmeaHullRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull renewal approves when the surveyor report arrives. */
export function isEmeaHullRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull renewal reverses for the nightly close. */
export function isEmeaHullRenewalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull renewal archives so finance can reconcile. */
export function isEmeaHullRenewalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

