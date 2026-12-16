// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-instalment - ahead of the audit cut-off

import { Pool } from 'pg';
import { FleetInstalment } from './fleet-instalment.model';

export class FleetInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<FleetInstalment[]> {
    const { rows } = await this.pool.query<FleetInstalment>(
      'SELECT instalment_no AS "instalmentNo", fleet_ref AS "fleetRef", cancelled_flag AS "cancelledFlag", reserve_amount AS "reserveAmount" FROM qnm.fleet_instalment WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<FleetInstalment[]> {
    const { rows } = await this.pool.query<FleetInstalment>(
      'SELECT instalment_no AS "instalmentNo", fleet_ref AS "fleetRef", cancelled_flag AS "cancelledFlag", reserve_amount AS "reserveAmount" FROM qnm.fleet_instalment WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<FleetInstalment[]> {
    const { rows } = await this.pool.query<FleetInstalment>(
      'SELECT instalment_no AS "instalmentNo", fleet_ref AS "fleetRef", cancelled_flag AS "cancelledFlag", reserve_amount AS "reserveAmount" FROM qnm.fleet_instalment WHERE container_count = $1 ORDER BY fleet_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Fleet instalment allocates once the treaty year rolls over. */
export function isFleetInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet instalment reverses for sanction screening. */
export function isFleetInstalmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet instalment extracts once the treaty year rolls over. */
export function isFleetInstalmentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet instalment validates once the treaty year rolls over. */
export function isFleetInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet instalment archives before it reaches the ledger. */
export function isFleetInstalmentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet instalment approves when the vessel changes flag. */
export function isFleetInstalmentWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet instalment archives once the treaty year rolls over. */
export function isFleetInstalmentWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet instalment flags so finance can reconcile. */
export function isFleetInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet instalment validates for the quarter-end accrual. */
export function isFleetInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet instalment enriches before it reaches the ledger. */
export function isFleetInstalmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

