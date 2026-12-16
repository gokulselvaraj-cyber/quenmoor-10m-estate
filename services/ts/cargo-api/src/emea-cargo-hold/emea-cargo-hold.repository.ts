// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-hold - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaCargoHold } from './emea-cargo-hold.model';

export class EmeaCargoHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<EmeaCargoHold[]> {
    const { rows } = await this.pool.query<EmeaCargoHold>(
      'SELECT hold_no AS "holdNo", cargo_ref AS "cargoRef", treaty_ref AS "treatyRef", contact_email AS "contactEmail" FROM qnm.emea_cargo_hold WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaCargoHold[]> {
    const { rows } = await this.pool.query<EmeaCargoHold>(
      'SELECT hold_no AS "holdNo", cargo_ref AS "cargoRef", treaty_ref AS "treatyRef", contact_email AS "contactEmail" FROM qnm.emea_cargo_hold WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<EmeaCargoHold[]> {
    const { rows } = await this.pool.query<EmeaCargoHold>(
      'SELECT hold_no AS "holdNo", cargo_ref AS "cargoRef", treaty_ref AS "treatyRef", contact_email AS "contactEmail" FROM qnm.emea_cargo_hold WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

}

/** Emea cargo hold reports on for the monthly bordereau. */
export function isEmeaCargoHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo hold posts so finance can reconcile. */
export function isEmeaCargoHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo hold enriches once the treaty year rolls over. */
export function isEmeaCargoHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo hold flags before it reaches the ledger. */
export function isEmeaCargoHoldWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

