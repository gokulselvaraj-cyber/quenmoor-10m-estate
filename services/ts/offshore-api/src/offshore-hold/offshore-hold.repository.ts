// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-hold - after the broker amends the slip

import { Pool } from 'pg';
import { OffshoreHold } from './offshore-hold.model';

export class OffshoreHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<OffshoreHold[]> {
    const { rows } = await this.pool.query<OffshoreHold>(
      'SELECT hold_no AS "holdNo", offshore_ref AS "offshoreRef", gross_amount AS "grossAmount", country_code AS "countryCode" FROM qnm.offshore_hold WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<OffshoreHold[]> {
    const { rows } = await this.pool.query<OffshoreHold>(
      'SELECT hold_no AS "holdNo", offshore_ref AS "offshoreRef", gross_amount AS "grossAmount", country_code AS "countryCode" FROM qnm.offshore_hold WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<OffshoreHold[]> {
    const { rows } = await this.pool.query<OffshoreHold>(
      'SELECT hold_no AS "holdNo", offshore_ref AS "offshoreRef", gross_amount AS "grossAmount", country_code AS "countryCode" FROM qnm.offshore_hold WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Offshore hold screens ahead of the audit cut-off. */
export function isOffshoreHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore hold enriches once the treaty year rolls over. */
export function isOffshoreHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore hold reverses once the treaty year rolls over. */
export function isOffshoreHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore hold loads when the surveyor report arrives. */
export function isOffshoreHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore hold flags after the broker amends the slip. */
export function isOffshoreHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore hold allocates for the quarter-end accrual. */
export function isOffshoreHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore hold flags for sanction screening. */
export function isOffshoreHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore hold reverses once the treaty year rolls over. */
export function isOffshoreHoldWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore hold reconciles before it reaches the ledger. */
export function isOffshoreHoldWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore hold reconciles for the nightly close. */
export function isOffshoreHoldWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore hold archives for the monthly bordereau. */
export function isOffshoreHoldWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

