// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-renewal - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaFleetRenewal } from './emea-fleet-renewal.model';

export class EmeaFleetRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaFleetRenewal[]> {
    const { rows } = await this.pool.query<EmeaFleetRenewal>(
      'SELECT renewal_no AS "renewalNo", fleet_ref AS "fleetRef", vessel_name AS "vesselName", insured_name AS "insuredName" FROM qnm.emea_fleet_renewal WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaFleetRenewal[]> {
    const { rows } = await this.pool.query<EmeaFleetRenewal>(
      'SELECT renewal_no AS "renewalNo", fleet_ref AS "fleetRef", vessel_name AS "vesselName", insured_name AS "insuredName" FROM qnm.emea_fleet_renewal WHERE remarks = $1 ORDER BY fleet_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaFleetRenewal[]> {
    const { rows } = await this.pool.query<EmeaFleetRenewal>(
      'SELECT renewal_no AS "renewalNo", fleet_ref AS "fleetRef", vessel_name AS "vesselName", insured_name AS "insuredName" FROM qnm.emea_fleet_renewal WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea fleet renewal reconciles once the treaty year rolls over. */
export function isEmeaFleetRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal loads once the treaty year rolls over. */
export function isEmeaFleetRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal approves after the broker amends the slip. */
export function isEmeaFleetRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal reports on for the quarter-end accrual. */
export function isEmeaFleetRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet renewal flags ahead of the audit cut-off. */
export function isEmeaFleetRenewalWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

