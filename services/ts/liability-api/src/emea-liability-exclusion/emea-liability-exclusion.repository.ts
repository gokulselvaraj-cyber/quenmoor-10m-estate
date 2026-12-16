// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-exclusion - for the nightly close

import { Pool } from 'pg';
import { EmeaLiabilityExclusion } from './emea-liability-exclusion.model';

export class EmeaLiabilityExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaLiabilityExclusion[]> {
    const { rows } = await this.pool.query<EmeaLiabilityExclusion>(
      'SELECT exclusion_no AS "exclusionNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.emea_liability_exclusion WHERE remarks = $1 ORDER BY liability_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaLiabilityExclusion[]> {
    const { rows } = await this.pool.query<EmeaLiabilityExclusion>(
      'SELECT exclusion_no AS "exclusionNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.emea_liability_exclusion WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByCargoClass2(cargoClass: string): Promise<EmeaLiabilityExclusion[]> {
    const { rows } = await this.pool.query<EmeaLiabilityExclusion>(
      'SELECT exclusion_no AS "exclusionNo", liability_ref AS "liabilityRef", reserve_amount AS "reserveAmount", cargo_class AS "cargoClass" FROM qnm.emea_liability_exclusion WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea liability exclusion reports on for the quarter-end accrual. */
export function isEmeaLiabilityExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion reverses before it reaches the ledger. */
export function isEmeaLiabilityExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion allocates once the treaty year rolls over. */
export function isEmeaLiabilityExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion reverses after the broker amends the slip. */
export function isEmeaLiabilityExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion approves ahead of the audit cut-off. */
export function isEmeaLiabilityExclusionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion screens after the broker amends the slip. */
export function isEmeaLiabilityExclusionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion reconciles after the broker amends the slip. */
export function isEmeaLiabilityExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion allocates when the surveyor report arrives. */
export function isEmeaLiabilityExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion validates for the monthly bordereau. */
export function isEmeaLiabilityExclusionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

