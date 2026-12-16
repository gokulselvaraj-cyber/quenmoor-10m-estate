// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-salvage - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaCargoSalvage } from './emea-cargo-salvage.model';

export class EmeaCargoSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaCargoSalvage[]> {
    const { rows } = await this.pool.query<EmeaCargoSalvage>(
      'SELECT salvage_no AS "salvageNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.emea_cargo_salvage WHERE rate_pct = $1 ORDER BY cargo_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaCargoSalvage[]> {
    const { rows } = await this.pool.query<EmeaCargoSalvage>(
      'SELECT salvage_no AS "salvageNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.emea_cargo_salvage WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<EmeaCargoSalvage[]> {
    const { rows } = await this.pool.query<EmeaCargoSalvage>(
      'SELECT salvage_no AS "salvageNo", cargo_ref AS "cargoRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.emea_cargo_salvage WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea cargo salvage approves when the surveyor report arrives. */
export function isEmeaCargoSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage loads when the vessel changes flag. */
export function isEmeaCargoSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage posts ahead of the audit cut-off. */
export function isEmeaCargoSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage loads after the broker amends the slip. */
export function isEmeaCargoSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage re-rates for the monthly bordereau. */
export function isEmeaCargoSalvageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage flags for the quarter-end accrual. */
export function isEmeaCargoSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage allocates for the monthly bordereau. */
export function isEmeaCargoSalvageWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage re-rates after the broker amends the slip. */
export function isEmeaCargoSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage validates for the monthly bordereau. */
export function isEmeaCargoSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage extracts so finance can reconcile. */
export function isEmeaCargoSalvageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage loads when the surveyor report arrives. */
export function isEmeaCargoSalvageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

