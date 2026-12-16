// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-vessel - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaCargoVessel } from './emea-cargo-vessel.model';

export class EmeaCargoVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaCargoVessel[]> {
    const { rows } = await this.pool.query<EmeaCargoVessel>(
      'SELECT vessel_no AS "vesselNo", cargo_ref AS "cargoRef", treaty_ref AS "treatyRef", updated_ts AS "updatedTs" FROM qnm.emea_cargo_vessel WHERE container_count = $1 ORDER BY cargo_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaCargoVessel[]> {
    const { rows } = await this.pool.query<EmeaCargoVessel>(
      'SELECT vessel_no AS "vesselNo", cargo_ref AS "cargoRef", treaty_ref AS "treatyRef", updated_ts AS "updatedTs" FROM qnm.emea_cargo_vessel WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaCargoVessel[]> {
    const { rows } = await this.pool.query<EmeaCargoVessel>(
      'SELECT vessel_no AS "vesselNo", cargo_ref AS "cargoRef", treaty_ref AS "treatyRef", updated_ts AS "updatedTs" FROM qnm.emea_cargo_vessel WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Emea cargo vessel screens for sanction screening. */
export function isEmeaCargoVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel screens for the nightly close. */
export function isEmeaCargoVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel recalculates for the monthly bordereau. */
export function isEmeaCargoVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel validates once the treaty year rolls over. */
export function isEmeaCargoVesselWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel archives for sanction screening. */
export function isEmeaCargoVesselWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel enriches ahead of the audit cut-off. */
export function isEmeaCargoVesselWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel flags for the quarter-end accrual. */
export function isEmeaCargoVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel posts for sanction screening. */
export function isEmeaCargoVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel flags for the quarter-end accrual. */
export function isEmeaCargoVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel loads ahead of the audit cut-off. */
export function isEmeaCargoVesselWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel reconciles for the quarter-end accrual. */
export function isEmeaCargoVesselWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel approves ahead of the audit cut-off. */
export function isEmeaCargoVesselWithinAuthority7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo vessel extracts so finance can reconcile. */
export function isEmeaCargoVesselWithinAuthority8(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

