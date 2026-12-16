// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-condition - ahead of the audit cut-off

import { Pool } from 'pg';
import { FleetCondition } from './fleet-condition.model';

export class FleetConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<FleetCondition[]> {
    const { rows } = await this.pool.query<FleetCondition>(
      'SELECT condition_no AS "conditionNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", quantity AS "quantity" FROM qnm.fleet_condition WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<FleetCondition[]> {
    const { rows } = await this.pool.query<FleetCondition>(
      'SELECT condition_no AS "conditionNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", quantity AS "quantity" FROM qnm.fleet_condition WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByGrossWeightKg2(grossWeightKg: number): Promise<FleetCondition[]> {
    const { rows } = await this.pool.query<FleetCondition>(
      'SELECT condition_no AS "conditionNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", quantity AS "quantity" FROM qnm.fleet_condition WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Fleet condition enriches so finance can reconcile. */
export function isFleetConditionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet condition loads once the treaty year rolls over. */
export function isFleetConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet condition flags for sanction screening. */
export function isFleetConditionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

