// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-manifest - before it reaches the ledger

import { Pool } from 'pg';
import { LiabilityManifest } from './liability-manifest.model';

export class LiabilityManifestRepository {
  constructor(private readonly pool: Pool) {}

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityManifest[]> {
    const { rows } = await this.pool.query<LiabilityManifest>(
      'SELECT manifest_no AS "manifestNo", liability_ref AS "liabilityRef", port_of_loading AS "portOfLoading", priority AS "priority" FROM qnm.liability_manifest WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<LiabilityManifest[]> {
    const { rows } = await this.pool.query<LiabilityManifest>(
      'SELECT manifest_no AS "manifestNo", liability_ref AS "liabilityRef", port_of_loading AS "portOfLoading", priority AS "priority" FROM qnm.liability_manifest WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByDeductibleAmount2(deductibleAmount: number): Promise<LiabilityManifest[]> {
    const { rows } = await this.pool.query<LiabilityManifest>(
      'SELECT manifest_no AS "manifestNo", liability_ref AS "liabilityRef", port_of_loading AS "portOfLoading", priority AS "priority" FROM qnm.liability_manifest WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Liability manifest approves for the quarter-end accrual. */
export function isLiabilityManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability manifest approves after the broker amends the slip. */
export function isLiabilityManifestWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability manifest validates for the quarter-end accrual. */
export function isLiabilityManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability manifest reconciles when the surveyor report arrives. */
export function isLiabilityManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability manifest loads when the surveyor report arrives. */
export function isLiabilityManifestWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability manifest reports on for the quarter-end accrual. */
export function isLiabilityManifestWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability manifest validates for the nightly close. */
export function isLiabilityManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability manifest re-rates for the nightly close. */
export function isLiabilityManifestWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability manifest posts once the treaty year rolls over. */
export function isLiabilityManifestWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability manifest reverses for the quarter-end accrual. */
export function isLiabilityManifestWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability manifest reverses for sanction screening. */
export function isLiabilityManifestWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

