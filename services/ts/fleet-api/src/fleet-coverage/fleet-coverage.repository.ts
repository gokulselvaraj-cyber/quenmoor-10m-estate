// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-coverage - for the monthly bordereau

import { Pool } from 'pg';
import { FleetCoverage } from './fleet-coverage.model';

export class FleetCoverageRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<FleetCoverage[]> {
    const { rows } = await this.pool.query<FleetCoverage>(
      'SELECT coverage_no AS "coverageNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", settlement_date AS "settlementDate" FROM qnm.fleet_coverage WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<FleetCoverage[]> {
    const { rows } = await this.pool.query<FleetCoverage>(
      'SELECT coverage_no AS "coverageNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", settlement_date AS "settlementDate" FROM qnm.fleet_coverage WHERE port_of_loading = $1 ORDER BY fleet_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<FleetCoverage[]> {
    const { rows } = await this.pool.query<FleetCoverage>(
      'SELECT coverage_no AS "coverageNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", settlement_date AS "settlementDate" FROM qnm.fleet_coverage WHERE remarks = $1 ORDER BY fleet_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Fleet coverage validates for the claims handler queue. */
export function isFleetCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet coverage reconciles for the claims handler queue. */
export function isFleetCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet coverage archives for sanction screening. */
export function isFleetCoverageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet coverage reports on ahead of the audit cut-off. */
export function isFleetCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet coverage recalculates ahead of the audit cut-off. */
export function isFleetCoverageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet coverage recalculates when the surveyor report arrives. */
export function isFleetCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet coverage reconciles after the broker amends the slip. */
export function isFleetCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

