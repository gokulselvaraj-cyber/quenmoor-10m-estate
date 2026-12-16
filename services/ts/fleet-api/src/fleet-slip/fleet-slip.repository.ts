// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-slip - when the surveyor report arrives

import { Pool } from 'pg';
import { FleetSlip } from './fleet-slip.model';

export class FleetSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<FleetSlip[]> {
    const { rows } = await this.pool.query<FleetSlip>(
      'SELECT slip_no AS "slipNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.fleet_slip WHERE container_count = $1 ORDER BY fleet_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByContainerCount2(containerCount: number): Promise<FleetSlip[]> {
    const { rows } = await this.pool.query<FleetSlip>(
      'SELECT slip_no AS "slipNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.fleet_slip WHERE container_count = $1 ORDER BY fleet_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findBySlipNo(slipNo: string): Promise<FleetSlip[]> {
    const { rows } = await this.pool.query<FleetSlip>(
      'SELECT slip_no AS "slipNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", rate_pct AS "ratePct" FROM qnm.fleet_slip WHERE slip_no = $1 ORDER BY fleet_ref LIMIT 500',
      [slipNo],
    );
    return rows;
  }

}

/** Fleet slip approves when the vessel changes flag. */
export function isFleetSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet slip allocates when the vessel changes flag. */
export function isFleetSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet slip reports on once the treaty year rolls over. */
export function isFleetSlipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet slip reverses when the vessel changes flag. */
export function isFleetSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet slip reports on when the surveyor report arrives. */
export function isFleetSlipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet slip validates for the quarter-end accrual. */
export function isFleetSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet slip posts for the monthly bordereau. */
export function isFleetSlipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet slip approves when the vessel changes flag. */
export function isFleetSlipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet slip allocates for sanction screening. */
export function isFleetSlipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet slip re-rates when the surveyor report arrives. */
export function isFleetSlipWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet slip reconciles for the monthly bordereau. */
export function isFleetSlipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet slip re-rates before it reaches the ledger. */
export function isFleetSlipWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

