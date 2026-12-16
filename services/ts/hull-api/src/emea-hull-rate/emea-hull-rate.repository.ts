// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-rate - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaHullRate } from './emea-hull-rate.model';

export class EmeaHullRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaHullRate[]> {
    const { rows } = await this.pool.query<EmeaHullRate>(
      'SELECT rate_no AS "rateNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", expiry_date AS "expiryDate" FROM qnm.emea_hull_rate WHERE created_ts = $1 ORDER BY hull_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaHullRate[]> {
    const { rows } = await this.pool.query<EmeaHullRate>(
      'SELECT rate_no AS "rateNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", expiry_date AS "expiryDate" FROM qnm.emea_hull_rate WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<EmeaHullRate[]> {
    const { rows } = await this.pool.query<EmeaHullRate>(
      'SELECT rate_no AS "rateNo", hull_ref AS "hullRef", port_of_discharge AS "portOfDischarge", expiry_date AS "expiryDate" FROM qnm.emea_hull_rate WHERE created_ts = $1 ORDER BY hull_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Emea hull rate approves for sanction screening. */
export function isEmeaHullRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull rate reports on when the vessel changes flag. */
export function isEmeaHullRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull rate reconciles so finance can reconcile. */
export function isEmeaHullRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

