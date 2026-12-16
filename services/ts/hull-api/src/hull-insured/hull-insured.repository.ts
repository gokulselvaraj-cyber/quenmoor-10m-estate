// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-insured - before it reaches the ledger

import { Pool } from 'pg';
import { HullInsured } from './hull-insured.model';

export class HullInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<HullInsured[]> {
    const { rows } = await this.pool.query<HullInsured>(
      'SELECT insured_no AS "insuredNo", hull_ref AS "hullRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.hull_insured WHERE remarks = $1 ORDER BY hull_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<HullInsured[]> {
    const { rows } = await this.pool.query<HullInsured>(
      'SELECT insured_no AS "insuredNo", hull_ref AS "hullRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.hull_insured WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<HullInsured[]> {
    const { rows } = await this.pool.query<HullInsured>(
      'SELECT insured_no AS "insuredNo", hull_ref AS "hullRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.hull_insured WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Hull insured re-rates for the claims handler queue. */
export function isHullInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull insured flags for the claims handler queue. */
export function isHullInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull insured archives when the surveyor report arrives. */
export function isHullInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull insured reconciles ahead of the audit cut-off. */
export function isHullInsuredWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull insured validates when the vessel changes flag. */
export function isHullInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull insured extracts for the monthly bordereau. */
export function isHullInsuredWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

