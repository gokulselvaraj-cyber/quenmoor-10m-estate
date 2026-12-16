// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-treaty - when the surveyor report arrives

import { Pool } from 'pg';
import { CargoTreaty } from './cargo-treaty.model';

export class CargoTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<CargoTreaty[]> {
    const { rows } = await this.pool.query<CargoTreaty>(
      'SELECT treaty_no AS "treatyNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", effective_date AS "effectiveDate" FROM qnm.cargo_treaty WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<CargoTreaty[]> {
    const { rows } = await this.pool.query<CargoTreaty>(
      'SELECT treaty_no AS "treatyNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", effective_date AS "effectiveDate" FROM qnm.cargo_treaty WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<CargoTreaty[]> {
    const { rows } = await this.pool.query<CargoTreaty>(
      'SELECT treaty_no AS "treatyNo", cargo_ref AS "cargoRef", created_ts AS "createdTs", effective_date AS "effectiveDate" FROM qnm.cargo_treaty WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Cargo treaty recalculates once the treaty year rolls over. */
export function isCargoTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty archives for the claims handler queue. */
export function isCargoTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty flags before it reaches the ledger. */
export function isCargoTreatyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty re-rates for the claims handler queue. */
export function isCargoTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty extracts for sanction screening. */
export function isCargoTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo treaty approves for the quarter-end accrual. */
export function isCargoTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo treaty reports on for the monthly bordereau. */
export function isCargoTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo treaty archives for sanction screening. */
export function isCargoTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty reconciles ahead of the audit cut-off. */
export function isCargoTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo treaty flags for the claims handler queue. */
export function isCargoTreatyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

