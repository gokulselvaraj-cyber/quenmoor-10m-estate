// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-inspection - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaFleetInspection } from './emea-fleet-inspection.model';

export class EmeaFleetInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaFleetInspection[]> {
    const { rows } = await this.pool.query<EmeaFleetInspection>(
      'SELECT inspection_no AS "inspectionNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", priority AS "priority" FROM qnm.emea_fleet_inspection WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaFleetInspection[]> {
    const { rows } = await this.pool.query<EmeaFleetInspection>(
      'SELECT inspection_no AS "inspectionNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", priority AS "priority" FROM qnm.emea_fleet_inspection WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaFleetInspection[]> {
    const { rows } = await this.pool.query<EmeaFleetInspection>(
      'SELECT inspection_no AS "inspectionNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", priority AS "priority" FROM qnm.emea_fleet_inspection WHERE priority = $1 ORDER BY fleet_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Emea fleet inspection reports on ahead of the audit cut-off. */
export function isEmeaFleetInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection validates after the broker amends the slip. */
export function isEmeaFleetInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection flags so finance can reconcile. */
export function isEmeaFleetInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection recalculates for the claims handler queue. */
export function isEmeaFleetInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection screens so finance can reconcile. */
export function isEmeaFleetInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection extracts when the surveyor report arrives. */
export function isEmeaFleetInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection archives after the broker amends the slip. */
export function isEmeaFleetInspectionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection posts once the treaty year rolls over. */
export function isEmeaFleetInspectionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection screens ahead of the audit cut-off. */
export function isEmeaFleetInspectionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection screens for the nightly close. */
export function isEmeaFleetInspectionWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection reverses when the vessel changes flag. */
export function isEmeaFleetInspectionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection posts for the nightly close. */
export function isEmeaFleetInspectionWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

