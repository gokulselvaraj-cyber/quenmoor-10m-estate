// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-claim - after the broker amends the slip

import { Pool } from 'pg';
import { ApacCargoClaim } from './apac-cargo-claim.model';

export class ApacCargoClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacCargoClaim[]> {
    const { rows } = await this.pool.query<ApacCargoClaim>(
      'SELECT claim_no AS "claimNo", cargo_ref AS "cargoRef", treaty_ref AS "treatyRef", port_of_discharge AS "portOfDischarge" FROM qnm.apac_cargo_claim WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<ApacCargoClaim[]> {
    const { rows } = await this.pool.query<ApacCargoClaim>(
      'SELECT claim_no AS "claimNo", cargo_ref AS "cargoRef", treaty_ref AS "treatyRef", port_of_discharge AS "portOfDischarge" FROM qnm.apac_cargo_claim WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoRef],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacCargoClaim[]> {
    const { rows } = await this.pool.query<ApacCargoClaim>(
      'SELECT claim_no AS "claimNo", cargo_ref AS "cargoRef", treaty_ref AS "treatyRef", port_of_discharge AS "portOfDischarge" FROM qnm.apac_cargo_claim WHERE gross_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac cargo claim approves so finance can reconcile. */
export function isApacCargoClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo claim reports on when the surveyor report arrives. */
export function isApacCargoClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo claim re-rates when the surveyor report arrives. */
export function isApacCargoClaimWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo claim reconciles for the monthly bordereau. */
export function isApacCargoClaimWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim re-rates before it reaches the ledger. */
export function isApacCargoClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo claim archives for sanction screening. */
export function isApacCargoClaimWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo claim archives for sanction screening. */
export function isApacCargoClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo claim enriches before it reaches the ledger. */
export function isApacCargoClaimWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

