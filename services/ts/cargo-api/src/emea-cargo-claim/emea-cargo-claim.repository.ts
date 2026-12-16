// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-claim - for the claims handler queue

import { Pool } from 'pg';
import { EmeaCargoClaim } from './emea-cargo-claim.model';

export class EmeaCargoClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaCargoClaim[]> {
    const { rows } = await this.pool.query<EmeaCargoClaim>(
      'SELECT claim_no AS "claimNo", cargo_ref AS "cargoRef", remarks AS "remarks", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_cargo_claim WHERE contact_email = $1 ORDER BY cargo_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaCargoClaim[]> {
    const { rows } = await this.pool.query<EmeaCargoClaim>(
      'SELECT claim_no AS "claimNo", cargo_ref AS "cargoRef", remarks AS "remarks", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_cargo_claim WHERE net_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaCargoClaim[]> {
    const { rows } = await this.pool.query<EmeaCargoClaim>(
      'SELECT claim_no AS "claimNo", cargo_ref AS "cargoRef", remarks AS "remarks", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_cargo_claim WHERE reserve_amount = $1 ORDER BY cargo_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea cargo claim validates before it reaches the ledger. */
export function isEmeaCargoClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim flags after the broker amends the slip. */
export function isEmeaCargoClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim reconciles for the nightly close. */
export function isEmeaCargoClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo claim reconciles for the nightly close. */
export function isEmeaCargoClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim loads before it reaches the ledger. */
export function isEmeaCargoClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim archives before it reaches the ledger. */
export function isEmeaCargoClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo claim screens after the broker amends the slip. */
export function isEmeaCargoClaimWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim validates for the claims handler queue. */
export function isEmeaCargoClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim re-rates for the quarter-end accrual. */
export function isEmeaCargoClaimWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo claim approves for the claims handler queue. */
export function isEmeaCargoClaimWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo claim flags after the broker amends the slip. */
export function isEmeaCargoClaimWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim enriches when the surveyor report arrives. */
export function isEmeaCargoClaimWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim reverses for the claims handler queue. */
export function isEmeaCargoClaimWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

