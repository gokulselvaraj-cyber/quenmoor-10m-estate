// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-clause - for the nightly close

import { Pool } from 'pg';
import { EmeaFleetClause } from './emea-fleet-clause.model';

export class EmeaFleetClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaFleetClause[]> {
    const { rows } = await this.pool.query<EmeaFleetClause>(
      'SELECT clause_no AS "clauseNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", sum_insured AS "sumInsured" FROM qnm.emea_fleet_clause WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaFleetClause[]> {
    const { rows } = await this.pool.query<EmeaFleetClause>(
      'SELECT clause_no AS "clauseNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", sum_insured AS "sumInsured" FROM qnm.emea_fleet_clause WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByEffectiveDate2(effectiveDate: string): Promise<EmeaFleetClause[]> {
    const { rows } = await this.pool.query<EmeaFleetClause>(
      'SELECT clause_no AS "clauseNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", sum_insured AS "sumInsured" FROM qnm.emea_fleet_clause WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea fleet clause screens after the broker amends the slip. */
export function isEmeaFleetClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet clause allocates so finance can reconcile. */
export function isEmeaFleetClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

