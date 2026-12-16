// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-exclusion - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaCargoExclusion } from './emea-cargo-exclusion.model';

export class EmeaCargoExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaCargoExclusion[]> {
    const { rows } = await this.pool.query<EmeaCargoExclusion>(
      'SELECT exclusion_no AS "exclusionNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.emea_cargo_exclusion WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaCargoExclusion[]> {
    const { rows } = await this.pool.query<EmeaCargoExclusion>(
      'SELECT exclusion_no AS "exclusionNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.emea_cargo_exclusion WHERE port_of_discharge = $1 ORDER BY cargo_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaCargoExclusion[]> {
    const { rows } = await this.pool.query<EmeaCargoExclusion>(
      'SELECT exclusion_no AS "exclusionNo", cargo_ref AS "cargoRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.emea_cargo_exclusion WHERE gross_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Emea cargo exclusion re-rates once the treaty year rolls over. */
export function isEmeaCargoExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion archives after the broker amends the slip. */
export function isEmeaCargoExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion approves for the monthly bordereau. */
export function isEmeaCargoExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion re-rates when the surveyor report arrives. */
export function isEmeaCargoExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion enriches for the quarter-end accrual. */
export function isEmeaCargoExclusionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion archives for the quarter-end accrual. */
export function isEmeaCargoExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion posts ahead of the audit cut-off. */
export function isEmeaCargoExclusionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion reports on for the quarter-end accrual. */
export function isEmeaCargoExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion recalculates for the claims handler queue. */
export function isEmeaCargoExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

