// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-insured - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaCargoInsured } from './emea-cargo-insured.model';

export class EmeaCargoInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaCargoInsured[]> {
    const { rows } = await this.pool.query<EmeaCargoInsured>(
      'SELECT insured_no AS "insuredNo", cargo_ref AS "cargoRef", status_code AS "statusCode", lien_flag AS "lienFlag" FROM qnm.emea_cargo_insured WHERE status_code = $1 ORDER BY cargo_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByStatusCode2(statusCode: string): Promise<EmeaCargoInsured[]> {
    const { rows } = await this.pool.query<EmeaCargoInsured>(
      'SELECT insured_no AS "insuredNo", cargo_ref AS "cargoRef", status_code AS "statusCode", lien_flag AS "lienFlag" FROM qnm.emea_cargo_insured WHERE status_code = $1 ORDER BY cargo_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaCargoInsured[]> {
    const { rows } = await this.pool.query<EmeaCargoInsured>(
      'SELECT insured_no AS "insuredNo", cargo_ref AS "cargoRef", status_code AS "statusCode", lien_flag AS "lienFlag" FROM qnm.emea_cargo_insured WHERE quantity = $1 ORDER BY cargo_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Emea cargo insured recalculates for the quarter-end accrual. */
export function isEmeaCargoInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo insured approves before it reaches the ledger. */
export function isEmeaCargoInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo insured validates when the surveyor report arrives. */
export function isEmeaCargoInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo insured reports on when the vessel changes flag. */
export function isEmeaCargoInsuredWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo insured posts so finance can reconcile. */
export function isEmeaCargoInsuredWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo insured reconciles before it reaches the ledger. */
export function isEmeaCargoInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo insured reverses before it reaches the ledger. */
export function isEmeaCargoInsuredWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo insured flags after the broker amends the slip. */
export function isEmeaCargoInsuredWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo insured posts before it reaches the ledger. */
export function isEmeaCargoInsuredWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

