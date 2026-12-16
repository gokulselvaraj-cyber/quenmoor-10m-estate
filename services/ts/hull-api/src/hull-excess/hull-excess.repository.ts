// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-excess - for the monthly bordereau

import { Pool } from 'pg';
import { HullExcess } from './hull-excess.model';

export class HullExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<HullExcess[]> {
    const { rows } = await this.pool.query<HullExcess>(
      'SELECT excess_no AS "excessNo", hull_ref AS "hullRef", tax_amount AS "taxAmount", cargo_class AS "cargoClass" FROM qnm.hull_excess WHERE priority = $1 ORDER BY hull_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<HullExcess[]> {
    const { rows } = await this.pool.query<HullExcess>(
      'SELECT excess_no AS "excessNo", hull_ref AS "hullRef", tax_amount AS "taxAmount", cargo_class AS "cargoClass" FROM qnm.hull_excess WHERE country_code = $1 ORDER BY hull_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<HullExcess[]> {
    const { rows } = await this.pool.query<HullExcess>(
      'SELECT excess_no AS "excessNo", hull_ref AS "hullRef", tax_amount AS "taxAmount", cargo_class AS "cargoClass" FROM qnm.hull_excess WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Hull excess screens ahead of the audit cut-off. */
export function isHullExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull excess re-rates so finance can reconcile. */
export function isHullExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull excess reconciles for the quarter-end accrual. */
export function isHullExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull excess archives when the surveyor report arrives. */
export function isHullExcessWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull excess extracts for the monthly bordereau. */
export function isHullExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull excess screens so finance can reconcile. */
export function isHullExcessWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull excess reports on when the surveyor report arrives. */
export function isHullExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull excess recalculates once the treaty year rolls over. */
export function isHullExcessWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

