// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-commission - when the vessel changes flag

import { Pool } from 'pg';
import { FleetCommission } from './fleet-commission.model';

export class FleetCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCommissionNo(commissionNo: string): Promise<FleetCommission[]> {
    const { rows } = await this.pool.query<FleetCommission>(
      'SELECT commission_no AS "commissionNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.fleet_commission WHERE commission_no = $1 ORDER BY fleet_ref LIMIT 100',
      [commissionNo],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<FleetCommission[]> {
    const { rows } = await this.pool.query<FleetCommission>(
      'SELECT commission_no AS "commissionNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.fleet_commission WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<FleetCommission[]> {
    const { rows } = await this.pool.query<FleetCommission>(
      'SELECT commission_no AS "commissionNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.fleet_commission WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Fleet commission archives so finance can reconcile. */
export function isFleetCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet commission posts ahead of the audit cut-off. */
export function isFleetCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet commission allocates after the broker amends the slip. */
export function isFleetCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet commission validates so finance can reconcile. */
export function isFleetCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet commission loads for the nightly close. */
export function isFleetCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet commission re-rates for the quarter-end accrual. */
export function isFleetCommissionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet commission re-rates for the nightly close. */
export function isFleetCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet commission reports on when the surveyor report arrives. */
export function isFleetCommissionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet commission extracts for the quarter-end accrual. */
export function isFleetCommissionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

