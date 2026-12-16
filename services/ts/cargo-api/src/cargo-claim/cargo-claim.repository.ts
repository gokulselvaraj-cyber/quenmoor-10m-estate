// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-claim - after the broker amends the slip

import { Pool } from 'pg';
import { CargoClaim } from './cargo-claim.model';

export class CargoClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<CargoClaim[]> {
    const { rows } = await this.pool.query<CargoClaim>(
      'SELECT claim_no AS "claimNo", cargo_ref AS "cargoRef", quantity AS "quantity", container_count AS "containerCount" FROM qnm.cargo_claim WHERE tax_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<CargoClaim[]> {
    const { rows } = await this.pool.query<CargoClaim>(
      'SELECT claim_no AS "claimNo", cargo_ref AS "cargoRef", quantity AS "quantity", container_count AS "containerCount" FROM qnm.cargo_claim WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<CargoClaim[]> {
    const { rows } = await this.pool.query<CargoClaim>(
      'SELECT claim_no AS "claimNo", cargo_ref AS "cargoRef", quantity AS "quantity", container_count AS "containerCount" FROM qnm.cargo_claim WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Cargo claim reports on for the claims handler queue. */
export function isCargoClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo claim extracts when the surveyor report arrives. */
export function isCargoClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo claim posts when the surveyor report arrives. */
export function isCargoClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo claim reconciles for the claims handler queue. */
export function isCargoClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo claim posts for the claims handler queue. */
export function isCargoClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo claim screens so finance can reconcile. */
export function isCargoClaimWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

