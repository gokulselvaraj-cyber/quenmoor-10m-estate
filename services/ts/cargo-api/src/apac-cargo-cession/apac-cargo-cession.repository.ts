// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-cession - for the claims handler queue

import { Pool } from 'pg';
import { ApacCargoCession } from './apac-cargo-cession.model';

export class ApacCargoCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacCargoCession[]> {
    const { rows } = await this.pool.query<ApacCargoCession>(
      'SELECT cession_no AS "cessionNo", cargo_ref AS "cargoRef", quantity AS "quantity", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_cargo_cession WHERE voyage_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacCargoCession[]> {
    const { rows } = await this.pool.query<ApacCargoCession>(
      'SELECT cession_no AS "cessionNo", cargo_ref AS "cargoRef", quantity AS "quantity", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_cargo_cession WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacCargoCession[]> {
    const { rows } = await this.pool.query<ApacCargoCession>(
      'SELECT cession_no AS "cessionNo", cargo_ref AS "cargoRef", quantity AS "quantity", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_cargo_cession WHERE status_code = $1 ORDER BY cargo_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Apac cargo cession loads when the vessel changes flag. */
export function isApacCargoCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cession validates when the vessel changes flag. */
export function isApacCargoCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo cession archives for the nightly close. */
export function isApacCargoCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cession re-rates when the surveyor report arrives. */
export function isApacCargoCessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cession archives after the broker amends the slip. */
export function isApacCargoCessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo cession flags for the quarter-end accrual. */
export function isApacCargoCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo cession reports on before it reaches the ledger. */
export function isApacCargoCessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo cession reports on when the vessel changes flag. */
export function isApacCargoCessionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo cession recalculates for the monthly bordereau. */
export function isApacCargoCessionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

