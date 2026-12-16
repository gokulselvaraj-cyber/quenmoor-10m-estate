// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-surveyor - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaFleetSurveyor } from './emea-fleet-surveyor.model';

export class EmeaFleetSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaFleetSurveyor[]> {
    const { rows } = await this.pool.query<EmeaFleetSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", container_count AS "containerCount" FROM qnm.emea_fleet_surveyor WHERE container_count = $1 ORDER BY fleet_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findBySurveyorNo(surveyorNo: string): Promise<EmeaFleetSurveyor[]> {
    const { rows } = await this.pool.query<EmeaFleetSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", container_count AS "containerCount" FROM qnm.emea_fleet_surveyor WHERE surveyor_no = $1 ORDER BY fleet_ref LIMIT 500',
      [surveyorNo],
    );
    return rows;
  }

  async findBySurveyorNo2(surveyorNo: string): Promise<EmeaFleetSurveyor[]> {
    const { rows } = await this.pool.query<EmeaFleetSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", container_count AS "containerCount" FROM qnm.emea_fleet_surveyor WHERE surveyor_no = $1 ORDER BY fleet_ref LIMIT 100',
      [surveyorNo],
    );
    return rows;
  }

}

/** Emea fleet surveyor enriches for the claims handler queue. */
export function isEmeaFleetSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor approves so finance can reconcile. */
export function isEmeaFleetSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor recalculates for the quarter-end accrual. */
export function isEmeaFleetSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor reconciles ahead of the audit cut-off. */
export function isEmeaFleetSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor reports on for the monthly bordereau. */
export function isEmeaFleetSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor validates once the treaty year rolls over. */
export function isEmeaFleetSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor posts when the vessel changes flag. */
export function isEmeaFleetSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor reports on ahead of the audit cut-off. */
export function isEmeaFleetSurveyorWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor reverses ahead of the audit cut-off. */
export function isEmeaFleetSurveyorWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet surveyor loads for the claims handler queue. */
export function isEmeaFleetSurveyorWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

