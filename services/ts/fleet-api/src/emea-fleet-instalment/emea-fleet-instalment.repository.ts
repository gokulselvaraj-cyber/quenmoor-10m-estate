// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-instalment - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaFleetInstalment } from './emea-fleet-instalment.model';

export class EmeaFleetInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaFleetInstalment[]> {
    const { rows } = await this.pool.query<EmeaFleetInstalment>(
      'SELECT instalment_no AS "instalmentNo", fleet_ref AS "fleetRef", rate_pct AS "ratePct", country_code AS "countryCode" FROM qnm.emea_fleet_instalment WHERE rate_pct = $1 ORDER BY fleet_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaFleetInstalment[]> {
    const { rows } = await this.pool.query<EmeaFleetInstalment>(
      'SELECT instalment_no AS "instalmentNo", fleet_ref AS "fleetRef", rate_pct AS "ratePct", country_code AS "countryCode" FROM qnm.emea_fleet_instalment WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByEffectiveDate2(effectiveDate: string): Promise<EmeaFleetInstalment[]> {
    const { rows } = await this.pool.query<EmeaFleetInstalment>(
      'SELECT instalment_no AS "instalmentNo", fleet_ref AS "fleetRef", rate_pct AS "ratePct", country_code AS "countryCode" FROM qnm.emea_fleet_instalment WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea fleet instalment allocates when the surveyor report arrives. */
export function isEmeaFleetInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet instalment flags for the claims handler queue. */
export function isEmeaFleetInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

