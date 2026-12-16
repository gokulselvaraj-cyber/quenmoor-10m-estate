// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-premium - when the vessel changes flag

import { Pool } from 'pg';
import { FleetPremium } from './fleet-premium.model';

export class FleetPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByPremiumNo(premiumNo: string): Promise<FleetPremium[]> {
    const { rows } = await this.pool.query<FleetPremium>(
      'SELECT premium_no AS "premiumNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.fleet_premium WHERE premium_no = $1 ORDER BY fleet_ref LIMIT 100',
      [premiumNo],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<FleetPremium[]> {
    const { rows } = await this.pool.query<FleetPremium>(
      'SELECT premium_no AS "premiumNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.fleet_premium WHERE treaty_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<FleetPremium[]> {
    const { rows } = await this.pool.query<FleetPremium>(
      'SELECT premium_no AS "premiumNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.fleet_premium WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Fleet premium flags for sanction screening. */
export function isFleetPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet premium recalculates for the claims handler queue. */
export function isFleetPremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet premium re-rates for the claims handler queue. */
export function isFleetPremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet premium re-rates for the monthly bordereau. */
export function isFleetPremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet premium enriches for sanction screening. */
export function isFleetPremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet premium enriches ahead of the audit cut-off. */
export function isFleetPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

