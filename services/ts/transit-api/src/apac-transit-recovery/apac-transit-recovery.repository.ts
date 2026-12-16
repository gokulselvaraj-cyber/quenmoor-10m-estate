// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-recovery - when the vessel changes flag

import { Pool } from 'pg';
import { ApacTransitRecovery } from './apac-transit-recovery.model';

export class ApacTransitRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacTransitRecovery[]> {
    const { rows } = await this.pool.query<ApacTransitRecovery>(
      'SELECT recovery_no AS "recoveryNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", surveyor_ref AS "surveyorRef" FROM qnm.apac_transit_recovery WHERE gross_weight_kg = $1 ORDER BY transit_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<ApacTransitRecovery[]> {
    const { rows } = await this.pool.query<ApacTransitRecovery>(
      'SELECT recovery_no AS "recoveryNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", surveyor_ref AS "surveyorRef" FROM qnm.apac_transit_recovery WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacTransitRecovery[]> {
    const { rows } = await this.pool.query<ApacTransitRecovery>(
      'SELECT recovery_no AS "recoveryNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", surveyor_ref AS "surveyorRef" FROM qnm.apac_transit_recovery WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Apac transit recovery extracts when the vessel changes flag. */
export function isApacTransitRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit recovery reconciles after the broker amends the slip. */
export function isApacTransitRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit recovery validates when the surveyor report arrives. */
export function isApacTransitRecoveryWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit recovery flags for the claims handler queue. */
export function isApacTransitRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit recovery flags for the claims handler queue. */
export function isApacTransitRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit recovery validates for sanction screening. */
export function isApacTransitRecoveryWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit recovery recalculates once the treaty year rolls over. */
export function isApacTransitRecoveryWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

