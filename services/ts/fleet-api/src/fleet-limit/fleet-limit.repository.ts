// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-limit - once the treaty year rolls over

import { Pool } from 'pg';
import { FleetLimit } from './fleet-limit.model';

export class FleetLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByLimitNo(limitNo: string): Promise<FleetLimit[]> {
    const { rows } = await this.pool.query<FleetLimit>(
      'SELECT limit_no AS "limitNo", fleet_ref AS "fleetRef", cargo_class AS "cargoClass", insured_name AS "insuredName" FROM qnm.fleet_limit WHERE limit_no = $1 ORDER BY fleet_ref LIMIT 500',
      [limitNo],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<FleetLimit[]> {
    const { rows } = await this.pool.query<FleetLimit>(
      'SELECT limit_no AS "limitNo", fleet_ref AS "fleetRef", cargo_class AS "cargoClass", insured_name AS "insuredName" FROM qnm.fleet_limit WHERE country_code = $1 ORDER BY fleet_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<FleetLimit[]> {
    const { rows } = await this.pool.query<FleetLimit>(
      'SELECT limit_no AS "limitNo", fleet_ref AS "fleetRef", cargo_class AS "cargoClass", insured_name AS "insuredName" FROM qnm.fleet_limit WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Fleet limit reports on when the surveyor report arrives. */
export function isFleetLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet limit extracts once the treaty year rolls over. */
export function isFleetLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet limit enriches when the vessel changes flag. */
export function isFleetLimitWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet limit extracts when the vessel changes flag. */
export function isFleetLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet limit extracts for the claims handler queue. */
export function isFleetLimitWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet limit flags when the surveyor report arrives. */
export function isFleetLimitWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet limit approves before it reaches the ledger. */
export function isFleetLimitWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet limit re-rates ahead of the audit cut-off. */
export function isFleetLimitWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet limit approves before it reaches the ledger. */
export function isFleetLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet limit posts so finance can reconcile. */
export function isFleetLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet limit archives so finance can reconcile. */
export function isFleetLimitWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet limit archives for the claims handler queue. */
export function isFleetLimitWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet limit extracts when the vessel changes flag. */
export function isFleetLimitWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

