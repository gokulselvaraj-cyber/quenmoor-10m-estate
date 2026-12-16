// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-salvage - for the monthly bordereau

import { Pool } from 'pg';
import { TransitSalvage } from './transit-salvage.model';

export class TransitSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByTransitRef(transitRef: string): Promise<TransitSalvage[]> {
    const { rows } = await this.pool.query<TransitSalvage>(
      'SELECT salvage_no AS "salvageNo", transit_ref AS "transitRef", created_ts AS "createdTs", rate_pct AS "ratePct" FROM qnm.transit_salvage WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<TransitSalvage[]> {
    const { rows } = await this.pool.query<TransitSalvage>(
      'SELECT salvage_no AS "salvageNo", transit_ref AS "transitRef", created_ts AS "createdTs", rate_pct AS "ratePct" FROM qnm.transit_salvage WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<TransitSalvage[]> {
    const { rows } = await this.pool.query<TransitSalvage>(
      'SELECT salvage_no AS "salvageNo", transit_ref AS "transitRef", created_ts AS "createdTs", rate_pct AS "ratePct" FROM qnm.transit_salvage WHERE effective_date = $1 ORDER BY transit_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Transit salvage re-rates for sanction screening. */
export function isTransitSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit salvage allocates when the vessel changes flag. */
export function isTransitSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit salvage validates once the treaty year rolls over. */
export function isTransitSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit salvage reconciles once the treaty year rolls over. */
export function isTransitSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit salvage reverses when the surveyor report arrives. */
export function isTransitSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit salvage screens after the broker amends the slip. */
export function isTransitSalvageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit salvage validates after the broker amends the slip. */
export function isTransitSalvageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit salvage loads when the vessel changes flag. */
export function isTransitSalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit salvage enriches so finance can reconcile. */
export function isTransitSalvageWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit salvage approves for the nightly close. */
export function isTransitSalvageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

