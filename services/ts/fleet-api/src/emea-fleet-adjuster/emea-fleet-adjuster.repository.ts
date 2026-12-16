// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-adjuster - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaFleetAdjuster } from './emea-fleet-adjuster.model';

export class EmeaFleetAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaFleetAdjuster[]> {
    const { rows } = await this.pool.query<EmeaFleetAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef" FROM qnm.emea_fleet_adjuster WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaFleetAdjuster[]> {
    const { rows } = await this.pool.query<EmeaFleetAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef" FROM qnm.emea_fleet_adjuster WHERE status_code = $1 ORDER BY fleet_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByAdjusterNo(adjusterNo: string): Promise<EmeaFleetAdjuster[]> {
    const { rows } = await this.pool.query<EmeaFleetAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", surveyor_ref AS "surveyorRef" FROM qnm.emea_fleet_adjuster WHERE adjuster_no = $1 ORDER BY fleet_ref LIMIT 100',
      [adjusterNo],
    );
    return rows;
  }

}

/** Emea fleet adjuster enriches for the monthly bordereau. */
export function isEmeaFleetAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster approves ahead of the audit cut-off. */
export function isEmeaFleetAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster recalculates before it reaches the ledger. */
export function isEmeaFleetAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster reconciles for the quarter-end accrual. */
export function isEmeaFleetAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster screens so finance can reconcile. */
export function isEmeaFleetAdjusterWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster archives once the treaty year rolls over. */
export function isEmeaFleetAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster reports on for sanction screening. */
export function isEmeaFleetAdjusterWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster extracts when the surveyor report arrives. */
export function isEmeaFleetAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster reverses after the broker amends the slip. */
export function isEmeaFleetAdjusterWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster posts after the broker amends the slip. */
export function isEmeaFleetAdjusterWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster flags for the monthly bordereau. */
export function isEmeaFleetAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster screens when the surveyor report arrives. */
export function isEmeaFleetAdjusterWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

