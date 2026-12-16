// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-lineslip - once the treaty year rolls over

import { Pool } from 'pg';
import { CargoLineslip } from './cargo-lineslip.model';

export class CargoLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<CargoLineslip[]> {
    const { rows } = await this.pool.query<CargoLineslip>(
      'SELECT lineslip_no AS "lineslipNo", cargo_ref AS "cargoRef", net_amount AS "netAmount", quantity AS "quantity" FROM qnm.cargo_lineslip WHERE quantity = $1 ORDER BY cargo_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<CargoLineslip[]> {
    const { rows } = await this.pool.query<CargoLineslip>(
      'SELECT lineslip_no AS "lineslipNo", cargo_ref AS "cargoRef", net_amount AS "netAmount", quantity AS "quantity" FROM qnm.cargo_lineslip WHERE remarks = $1 ORDER BY cargo_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByQuantity2(quantity: number): Promise<CargoLineslip[]> {
    const { rows } = await this.pool.query<CargoLineslip>(
      'SELECT lineslip_no AS "lineslipNo", cargo_ref AS "cargoRef", net_amount AS "netAmount", quantity AS "quantity" FROM qnm.cargo_lineslip WHERE quantity = $1 ORDER BY cargo_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Cargo lineslip flags when the vessel changes flag. */
export function isCargoLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo lineslip recalculates for the claims handler queue. */
export function isCargoLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo lineslip allocates after the broker amends the slip. */
export function isCargoLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo lineslip approves when the vessel changes flag. */
export function isCargoLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo lineslip flags when the vessel changes flag. */
export function isCargoLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo lineslip screens when the vessel changes flag. */
export function isCargoLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo lineslip validates when the surveyor report arrives. */
export function isCargoLineslipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo lineslip extracts ahead of the audit cut-off. */
export function isCargoLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo lineslip screens when the surveyor report arrives. */
export function isCargoLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo lineslip reconciles for the monthly bordereau. */
export function isCargoLineslipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo lineslip validates after the broker amends the slip. */
export function isCargoLineslipWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

