// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-excess - for the monthly bordereau

import { Pool } from 'pg';
import { FleetExcess } from './fleet-excess.model';

export class FleetExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<FleetExcess[]> {
    const { rows } = await this.pool.query<FleetExcess>(
      'SELECT excess_no AS "excessNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", approved_flag AS "approvedFlag" FROM qnm.fleet_excess WHERE priority = $1 ORDER BY fleet_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<FleetExcess[]> {
    const { rows } = await this.pool.query<FleetExcess>(
      'SELECT excess_no AS "excessNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", approved_flag AS "approvedFlag" FROM qnm.fleet_excess WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<FleetExcess[]> {
    const { rows } = await this.pool.query<FleetExcess>(
      'SELECT excess_no AS "excessNo", fleet_ref AS "fleetRef", broker_ref AS "brokerRef", approved_flag AS "approvedFlag" FROM qnm.fleet_excess WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Fleet excess recalculates when the vessel changes flag. */
export function isFleetExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet excess posts for sanction screening. */
export function isFleetExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet excess screens when the vessel changes flag. */
export function isFleetExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet excess screens for the nightly close. */
export function isFleetExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet excess screens ahead of the audit cut-off. */
export function isFleetExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet excess loads ahead of the audit cut-off. */
export function isFleetExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet excess re-rates for the claims handler queue. */
export function isFleetExcessWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet excess allocates for the monthly bordereau. */
export function isFleetExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet excess approves when the vessel changes flag. */
export function isFleetExcessWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet excess validates once the treaty year rolls over. */
export function isFleetExcessWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet excess loads for the claims handler queue. */
export function isFleetExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet excess re-rates for the monthly bordereau. */
export function isFleetExcessWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

