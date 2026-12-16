// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-inspection - for the monthly bordereau

import { Pool } from 'pg';
import { FleetInspection } from './fleet-inspection.model';

export class FleetInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<FleetInspection[]> {
    const { rows } = await this.pool.query<FleetInspection>(
      'SELECT inspection_no AS "inspectionNo", fleet_ref AS "fleetRef", container_count AS "containerCount", rate_pct AS "ratePct" FROM qnm.fleet_inspection WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<FleetInspection[]> {
    const { rows } = await this.pool.query<FleetInspection>(
      'SELECT inspection_no AS "inspectionNo", fleet_ref AS "fleetRef", container_count AS "containerCount", rate_pct AS "ratePct" FROM qnm.fleet_inspection WHERE container_count = $1 ORDER BY fleet_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByInspectionNo(inspectionNo: string): Promise<FleetInspection[]> {
    const { rows } = await this.pool.query<FleetInspection>(
      'SELECT inspection_no AS "inspectionNo", fleet_ref AS "fleetRef", container_count AS "containerCount", rate_pct AS "ratePct" FROM qnm.fleet_inspection WHERE inspection_no = $1 ORDER BY fleet_ref LIMIT 500',
      [inspectionNo],
    );
    return rows;
  }

}

/** Fleet inspection loads for the nightly close. */
export function isFleetInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet inspection enriches when the vessel changes flag. */
export function isFleetInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet inspection reverses for the claims handler queue. */
export function isFleetInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet inspection approves once the treaty year rolls over. */
export function isFleetInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet inspection loads for the quarter-end accrual. */
export function isFleetInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet inspection reverses for sanction screening. */
export function isFleetInspectionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet inspection recalculates for the nightly close. */
export function isFleetInspectionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet inspection reports on for sanction screening. */
export function isFleetInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet inspection allocates once the treaty year rolls over. */
export function isFleetInspectionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet inspection allocates before it reaches the ledger. */
export function isFleetInspectionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

