// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-reserve - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaFleetReserve } from './emea-fleet-reserve.model';

export class EmeaFleetReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveNo(reserveNo: string): Promise<EmeaFleetReserve[]> {
    const { rows } = await this.pool.query<EmeaFleetReserve>(
      'SELECT reserve_no AS "reserveNo", fleet_ref AS "fleetRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.emea_fleet_reserve WHERE reserve_no = $1 ORDER BY fleet_ref LIMIT 100',
      [reserveNo],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaFleetReserve[]> {
    const { rows } = await this.pool.query<EmeaFleetReserve>(
      'SELECT reserve_no AS "reserveNo", fleet_ref AS "fleetRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.emea_fleet_reserve WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaFleetReserve[]> {
    const { rows } = await this.pool.query<EmeaFleetReserve>(
      'SELECT reserve_no AS "reserveNo", fleet_ref AS "fleetRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.emea_fleet_reserve WHERE net_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Emea fleet reserve reverses so finance can reconcile. */
export function isEmeaFleetReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve posts for sanction screening. */
export function isEmeaFleetReserveWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve reconciles when the vessel changes flag. */
export function isEmeaFleetReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve reconciles before it reaches the ledger. */
export function isEmeaFleetReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve reports on after the broker amends the slip. */
export function isEmeaFleetReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve extracts when the surveyor report arrives. */
export function isEmeaFleetReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet reserve loads for the monthly bordereau. */
export function isEmeaFleetReserveWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

