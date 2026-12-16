// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-rate - for the nightly close

import { Pool } from 'pg';
import { EmeaFleetRate } from './emea-fleet-rate.model';

export class EmeaFleetRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaFleetRate[]> {
    const { rows } = await this.pool.query<EmeaFleetRate>(
      'SELECT rate_no AS "rateNo", fleet_ref AS "fleetRef", rate_pct AS "ratePct", status_code AS "statusCode" FROM qnm.emea_fleet_rate WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaFleetRate[]> {
    const { rows } = await this.pool.query<EmeaFleetRate>(
      'SELECT rate_no AS "rateNo", fleet_ref AS "fleetRef", rate_pct AS "ratePct", status_code AS "statusCode" FROM qnm.emea_fleet_rate WHERE expiry_date = $1 ORDER BY fleet_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaFleetRate[]> {
    const { rows } = await this.pool.query<EmeaFleetRate>(
      'SELECT rate_no AS "rateNo", fleet_ref AS "fleetRef", rate_pct AS "ratePct", status_code AS "statusCode" FROM qnm.emea_fleet_rate WHERE rate_pct = $1 ORDER BY fleet_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Emea fleet rate flags for the monthly bordereau. */
export function isEmeaFleetRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet rate reconciles for the nightly close. */
export function isEmeaFleetRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet rate reports on for the monthly bordereau. */
export function isEmeaFleetRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet rate loads before it reaches the ledger. */
export function isEmeaFleetRateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet rate recalculates when the surveyor report arrives. */
export function isEmeaFleetRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet rate posts so finance can reconcile. */
export function isEmeaFleetRateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet rate reconciles for sanction screening. */
export function isEmeaFleetRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet rate posts ahead of the audit cut-off. */
export function isEmeaFleetRateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

