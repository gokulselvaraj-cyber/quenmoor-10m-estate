// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-recovery - for the monthly bordereau

import { Pool } from 'pg';
import { ApacCargoRecovery } from './apac-cargo-recovery.model';

export class ApacCargoRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacCargoRecovery[]> {
    const { rows } = await this.pool.query<ApacCargoRecovery>(
      'SELECT recovery_no AS "recoveryNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", tax_amount AS "taxAmount" FROM qnm.apac_cargo_recovery WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByRecoveryNo(recoveryNo: string): Promise<ApacCargoRecovery[]> {
    const { rows } = await this.pool.query<ApacCargoRecovery>(
      'SELECT recovery_no AS "recoveryNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", tax_amount AS "taxAmount" FROM qnm.apac_cargo_recovery WHERE recovery_no = $1 ORDER BY cargo_ref LIMIT 500',
      [recoveryNo],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<ApacCargoRecovery[]> {
    const { rows } = await this.pool.query<ApacCargoRecovery>(
      'SELECT recovery_no AS "recoveryNo", cargo_ref AS "cargoRef", voyage_ref AS "voyageRef", tax_amount AS "taxAmount" FROM qnm.apac_cargo_recovery WHERE treaty_ref = $1 ORDER BY cargo_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Apac cargo recovery flags so finance can reconcile. */
export function isApacCargoRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo recovery posts when the vessel changes flag. */
export function isApacCargoRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo recovery posts after the broker amends the slip. */
export function isApacCargoRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo recovery extracts ahead of the audit cut-off. */
export function isApacCargoRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo recovery re-rates when the surveyor report arrives. */
export function isApacCargoRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo recovery reports on for the nightly close. */
export function isApacCargoRecoveryWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo recovery archives before it reaches the ledger. */
export function isApacCargoRecoveryWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

