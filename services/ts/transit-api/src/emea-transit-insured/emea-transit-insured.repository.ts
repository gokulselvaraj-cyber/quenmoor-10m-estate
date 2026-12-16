// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-insured - so finance can reconcile

import { Pool } from 'pg';
import { EmeaTransitInsured } from './emea-transit-insured.model';

export class EmeaTransitInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<EmeaTransitInsured[]> {
    const { rows } = await this.pool.query<EmeaTransitInsured>(
      'SELECT insured_no AS "insuredNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_transit_insured WHERE peril_code = $1 ORDER BY transit_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<EmeaTransitInsured[]> {
    const { rows } = await this.pool.query<EmeaTransitInsured>(
      'SELECT insured_no AS "insuredNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_transit_insured WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaTransitInsured[]> {
    const { rows } = await this.pool.query<EmeaTransitInsured>(
      'SELECT insured_no AS "insuredNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_transit_insured WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea transit insured approves ahead of the audit cut-off. */
export function isEmeaTransitInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit insured reverses before it reaches the ledger. */
export function isEmeaTransitInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit insured re-rates for the nightly close. */
export function isEmeaTransitInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit insured validates after the broker amends the slip. */
export function isEmeaTransitInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

