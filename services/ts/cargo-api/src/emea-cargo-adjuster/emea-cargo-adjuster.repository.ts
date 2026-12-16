// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-adjuster - so finance can reconcile

import { Pool } from 'pg';
import { EmeaCargoAdjuster } from './emea-cargo-adjuster.model';

export class EmeaCargoAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaCargoAdjuster[]> {
    const { rows } = await this.pool.query<EmeaCargoAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", port_of_loading AS "portOfLoading" FROM qnm.emea_cargo_adjuster WHERE gross_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaCargoAdjuster[]> {
    const { rows } = await this.pool.query<EmeaCargoAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", port_of_loading AS "portOfLoading" FROM qnm.emea_cargo_adjuster WHERE cargo_class = $1 ORDER BY cargo_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByAdjusterNo(adjusterNo: string): Promise<EmeaCargoAdjuster[]> {
    const { rows } = await this.pool.query<EmeaCargoAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", port_of_loading AS "portOfLoading" FROM qnm.emea_cargo_adjuster WHERE adjuster_no = $1 ORDER BY cargo_ref LIMIT 100',
      [adjusterNo],
    );
    return rows;
  }

}

/** Emea cargo adjuster loads for sanction screening. */
export function isEmeaCargoAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster screens after the broker amends the slip. */
export function isEmeaCargoAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster reconciles when the surveyor report arrives. */
export function isEmeaCargoAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster extracts for sanction screening. */
export function isEmeaCargoAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster allocates once the treaty year rolls over. */
export function isEmeaCargoAdjusterWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster validates after the broker amends the slip. */
export function isEmeaCargoAdjusterWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster loads once the treaty year rolls over. */
export function isEmeaCargoAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster recalculates ahead of the audit cut-off. */
export function isEmeaCargoAdjusterWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster screens for the nightly close. */
export function isEmeaCargoAdjusterWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster posts for the nightly close. */
export function isEmeaCargoAdjusterWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster reconciles before it reaches the ledger. */
export function isEmeaCargoAdjusterWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster archives so finance can reconcile. */
export function isEmeaCargoAdjusterWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster recalculates once the treaty year rolls over. */
export function isEmeaCargoAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

