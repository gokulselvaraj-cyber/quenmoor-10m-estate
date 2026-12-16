// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-condition - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaFleetCondition } from './emea-fleet-condition.model';

export class EmeaFleetConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaFleetCondition[]> {
    const { rows } = await this.pool.query<EmeaFleetCondition>(
      'SELECT condition_no AS "conditionNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", remarks AS "remarks" FROM qnm.emea_fleet_condition WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaFleetCondition[]> {
    const { rows } = await this.pool.query<EmeaFleetCondition>(
      'SELECT condition_no AS "conditionNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", remarks AS "remarks" FROM qnm.emea_fleet_condition WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByConditionNo(conditionNo: string): Promise<EmeaFleetCondition[]> {
    const { rows } = await this.pool.query<EmeaFleetCondition>(
      'SELECT condition_no AS "conditionNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", remarks AS "remarks" FROM qnm.emea_fleet_condition WHERE condition_no = $1 ORDER BY fleet_ref LIMIT 500',
      [conditionNo],
    );
    return rows;
  }

}

/** Emea fleet condition extracts when the vessel changes flag. */
export function isEmeaFleetConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition reports on so finance can reconcile. */
export function isEmeaFleetConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet condition approves for the claims handler queue. */
export function isEmeaFleetConditionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet condition extracts so finance can reconcile. */
export function isEmeaFleetConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition approves before it reaches the ledger. */
export function isEmeaFleetConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet condition extracts for the monthly bordereau. */
export function isEmeaFleetConditionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet condition allocates for the nightly close. */
export function isEmeaFleetConditionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet condition recalculates when the surveyor report arrives. */
export function isEmeaFleetConditionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition re-rates when the surveyor report arrives. */
export function isEmeaFleetConditionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet condition archives after the broker amends the slip. */
export function isEmeaFleetConditionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet condition archives when the vessel changes flag. */
export function isEmeaFleetConditionWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

