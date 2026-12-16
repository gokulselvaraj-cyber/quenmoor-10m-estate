// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-coverage - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaFleetCoverage } from './emea-fleet-coverage.model';

export class EmeaFleetCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaFleetCoverage[]> {
    const { rows } = await this.pool.query<EmeaFleetCoverage>(
      'SELECT coverage_no AS "coverageNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", voyage_ref AS "voyageRef" FROM qnm.emea_fleet_coverage WHERE country_code = $1 ORDER BY fleet_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetCoverage[]> {
    const { rows } = await this.pool.query<EmeaFleetCoverage>(
      'SELECT coverage_no AS "coverageNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", voyage_ref AS "voyageRef" FROM qnm.emea_fleet_coverage WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaFleetCoverage[]> {
    const { rows } = await this.pool.query<EmeaFleetCoverage>(
      'SELECT coverage_no AS "coverageNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", voyage_ref AS "voyageRef" FROM qnm.emea_fleet_coverage WHERE status_code = $1 ORDER BY fleet_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Emea fleet coverage posts for the claims handler queue. */
export function isEmeaFleetCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage approves for the claims handler queue. */
export function isEmeaFleetCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage screens when the surveyor report arrives. */
export function isEmeaFleetCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage reconciles for the claims handler queue. */
export function isEmeaFleetCoverageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

