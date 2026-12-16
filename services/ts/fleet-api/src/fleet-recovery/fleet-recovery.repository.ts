// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-recovery - ahead of the audit cut-off

import { Pool } from 'pg';
import { FleetRecovery } from './fleet-recovery.model';

export class FleetRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<FleetRecovery[]> {
    const { rows } = await this.pool.query<FleetRecovery>(
      'SELECT recovery_no AS "recoveryNo", fleet_ref AS "fleetRef", line_count AS "lineCount", created_ts AS "createdTs" FROM qnm.fleet_recovery WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByRecoveryNo(recoveryNo: string): Promise<FleetRecovery[]> {
    const { rows } = await this.pool.query<FleetRecovery>(
      'SELECT recovery_no AS "recoveryNo", fleet_ref AS "fleetRef", line_count AS "lineCount", created_ts AS "createdTs" FROM qnm.fleet_recovery WHERE recovery_no = $1 ORDER BY fleet_ref LIMIT 100',
      [recoveryNo],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<FleetRecovery[]> {
    const { rows } = await this.pool.query<FleetRecovery>(
      'SELECT recovery_no AS "recoveryNo", fleet_ref AS "fleetRef", line_count AS "lineCount", created_ts AS "createdTs" FROM qnm.fleet_recovery WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Fleet recovery archives after the broker amends the slip. */
export function isFleetRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet recovery reports on for the monthly bordereau. */
export function isFleetRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet recovery loads for the quarter-end accrual. */
export function isFleetRecoveryWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet recovery recalculates for the quarter-end accrual. */
export function isFleetRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet recovery approves when the surveyor report arrives. */
export function isFleetRecoveryWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet recovery posts after the broker amends the slip. */
export function isFleetRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet recovery validates once the treaty year rolls over. */
export function isFleetRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet recovery recalculates so finance can reconcile. */
export function isFleetRecoveryWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet recovery flags for the monthly bordereau. */
export function isFleetRecoveryWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

