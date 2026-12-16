// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-treaty - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaFleetTreaty } from './emea-fleet-treaty.model';

export class EmeaFleetTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<EmeaFleetTreaty[]> {
    const { rows } = await this.pool.query<EmeaFleetTreaty>(
      'SELECT treaty_no AS "treatyNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", vessel_name AS "vesselName" FROM qnm.emea_fleet_treaty WHERE quantity = $1 ORDER BY fleet_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaFleetTreaty[]> {
    const { rows } = await this.pool.query<EmeaFleetTreaty>(
      'SELECT treaty_no AS "treatyNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", vessel_name AS "vesselName" FROM qnm.emea_fleet_treaty WHERE currency_code = $1 ORDER BY fleet_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaFleetTreaty[]> {
    const { rows } = await this.pool.query<EmeaFleetTreaty>(
      'SELECT treaty_no AS "treatyNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", vessel_name AS "vesselName" FROM qnm.emea_fleet_treaty WHERE remarks = $1 ORDER BY fleet_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Emea fleet treaty validates before it reaches the ledger. */
export function isEmeaFleetTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty posts for the monthly bordereau. */
export function isEmeaFleetTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty allocates ahead of the audit cut-off. */
export function isEmeaFleetTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty recalculates after the broker amends the slip. */
export function isEmeaFleetTreatyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty screens once the treaty year rolls over. */
export function isEmeaFleetTreatyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty posts when the surveyor report arrives. */
export function isEmeaFleetTreatyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty recalculates when the surveyor report arrives. */
export function isEmeaFleetTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty reports on when the vessel changes flag. */
export function isEmeaFleetTreatyWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty re-rates when the vessel changes flag. */
export function isEmeaFleetTreatyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet treaty loads for the claims handler queue. */
export function isEmeaFleetTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

