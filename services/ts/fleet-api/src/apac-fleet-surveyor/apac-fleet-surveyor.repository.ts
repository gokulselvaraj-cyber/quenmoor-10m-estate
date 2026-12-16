// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-surveyor - when the vessel changes flag

import { Pool } from 'pg';
import { ApacFleetSurveyor } from './apac-fleet-surveyor.model';

export class ApacFleetSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ApacFleetSurveyor[]> {
    const { rows } = await this.pool.query<ApacFleetSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", fleet_ref AS "fleetRef", created_ts AS "createdTs", treaty_ref AS "treatyRef" FROM qnm.apac_fleet_surveyor WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacFleetSurveyor[]> {
    const { rows } = await this.pool.query<ApacFleetSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", fleet_ref AS "fleetRef", created_ts AS "createdTs", treaty_ref AS "treatyRef" FROM qnm.apac_fleet_surveyor WHERE container_count = $1 ORDER BY fleet_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacFleetSurveyor[]> {
    const { rows } = await this.pool.query<ApacFleetSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", fleet_ref AS "fleetRef", created_ts AS "createdTs", treaty_ref AS "treatyRef" FROM qnm.apac_fleet_surveyor WHERE status_code = $1 ORDER BY fleet_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Apac fleet surveyor reverses for the monthly bordereau. */
export function isApacFleetSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor reconciles after the broker amends the slip. */
export function isApacFleetSurveyorWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor recalculates ahead of the audit cut-off. */
export function isApacFleetSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor reports on for the monthly bordereau. */
export function isApacFleetSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor loads for the monthly bordereau. */
export function isApacFleetSurveyorWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor reconciles so finance can reconcile. */
export function isApacFleetSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor re-rates once the treaty year rolls over. */
export function isApacFleetSurveyorWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet surveyor reverses for sanction screening. */
export function isApacFleetSurveyorWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

