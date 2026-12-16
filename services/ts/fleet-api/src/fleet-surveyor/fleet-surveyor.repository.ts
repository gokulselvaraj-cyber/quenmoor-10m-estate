// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-surveyor - so finance can reconcile

import { Pool } from 'pg';
import { FleetSurveyor } from './fleet-surveyor.model';

export class FleetSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<FleetSurveyor[]> {
    const { rows } = await this.pool.query<FleetSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.fleet_surveyor WHERE port_of_loading = $1 ORDER BY fleet_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<FleetSurveyor[]> {
    const { rows } = await this.pool.query<FleetSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.fleet_surveyor WHERE settlement_date = $1 ORDER BY fleet_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<FleetSurveyor[]> {
    const { rows } = await this.pool.query<FleetSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.fleet_surveyor WHERE container_count = $1 ORDER BY fleet_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Fleet surveyor re-rates for the quarter-end accrual. */
export function isFleetSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet surveyor enriches so finance can reconcile. */
export function isFleetSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet surveyor recalculates once the treaty year rolls over. */
export function isFleetSurveyorWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet surveyor reverses for the quarter-end accrual. */
export function isFleetSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

