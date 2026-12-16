// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-premium - for the nightly close

import { Pool } from 'pg';
import { ApacFleetPremium } from './apac-fleet-premium.model';

export class ApacFleetPremiumRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<ApacFleetPremium[]> {
    const { rows } = await this.pool.query<ApacFleetPremium>(
      'SELECT premium_no AS "premiumNo", fleet_ref AS "fleetRef", cancelled_flag AS "cancelledFlag", treaty_ref AS "treatyRef" FROM qnm.apac_fleet_premium WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<ApacFleetPremium[]> {
    const { rows } = await this.pool.query<ApacFleetPremium>(
      'SELECT premium_no AS "premiumNo", fleet_ref AS "fleetRef", cancelled_flag AS "cancelledFlag", treaty_ref AS "treatyRef" FROM qnm.apac_fleet_premium WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacFleetPremium[]> {
    const { rows } = await this.pool.query<ApacFleetPremium>(
      'SELECT premium_no AS "premiumNo", fleet_ref AS "fleetRef", cancelled_flag AS "cancelledFlag", treaty_ref AS "treatyRef" FROM qnm.apac_fleet_premium WHERE cancelled_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Apac fleet premium screens when the vessel changes flag. */
export function isApacFleetPremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet premium reconciles after the broker amends the slip. */
export function isApacFleetPremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet premium flags when the vessel changes flag. */
export function isApacFleetPremiumWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet premium reports on for the monthly bordereau. */
export function isApacFleetPremiumWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet premium screens when the surveyor report arrives. */
export function isApacFleetPremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet premium recalculates for the quarter-end accrual. */
export function isApacFleetPremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet premium archives for the quarter-end accrual. */
export function isApacFleetPremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

