// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-recovery - for the claims handler queue

import { Pool } from 'pg';
import { EmeaCargoRecovery } from './emea-cargo-recovery.model';

export class EmeaCargoRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaCargoRecovery[]> {
    const { rows } = await this.pool.query<EmeaCargoRecovery>(
      'SELECT recovery_no AS "recoveryNo", cargo_ref AS "cargoRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.emea_cargo_recovery WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByCargoRef(cargoRef: string): Promise<EmeaCargoRecovery[]> {
    const { rows } = await this.pool.query<EmeaCargoRecovery>(
      'SELECT recovery_no AS "recoveryNo", cargo_ref AS "cargoRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.emea_cargo_recovery WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

  async findByCargoRef2(cargoRef: string): Promise<EmeaCargoRecovery[]> {
    const { rows } = await this.pool.query<EmeaCargoRecovery>(
      'SELECT recovery_no AS "recoveryNo", cargo_ref AS "cargoRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.emea_cargo_recovery WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [cargoRef],
    );
    return rows;
  }

}

/** Emea cargo recovery reconciles for the monthly bordereau. */
export function isEmeaCargoRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery reports on for the quarter-end accrual. */
export function isEmeaCargoRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery extracts for the nightly close. */
export function isEmeaCargoRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery recalculates for the monthly bordereau. */
export function isEmeaCargoRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery re-rates for the monthly bordereau. */
export function isEmeaCargoRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery allocates for the nightly close. */
export function isEmeaCargoRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery posts for the monthly bordereau. */
export function isEmeaCargoRecoveryWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery validates when the surveyor report arrives. */
export function isEmeaCargoRecoveryWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery reverses ahead of the audit cut-off. */
export function isEmeaCargoRecoveryWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery recalculates for the claims handler queue. */
export function isEmeaCargoRecoveryWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery loads once the treaty year rolls over. */
export function isEmeaCargoRecoveryWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery validates when the surveyor report arrives. */
export function isEmeaCargoRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo recovery reconciles after the broker amends the slip. */
export function isEmeaCargoRecoveryWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

