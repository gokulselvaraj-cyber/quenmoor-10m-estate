// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-referral - for sanction screening

import { Pool } from 'pg';
import { EmeaCargoReferral } from './emea-cargo-referral.model';

export class EmeaCargoReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaCargoReferral[]> {
    const { rows } = await this.pool.query<EmeaCargoReferral>(
      'SELECT referral_no AS "referralNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", updated_ts AS "updatedTs" FROM qnm.emea_cargo_referral WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaCargoReferral[]> {
    const { rows } = await this.pool.query<EmeaCargoReferral>(
      'SELECT referral_no AS "referralNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", updated_ts AS "updatedTs" FROM qnm.emea_cargo_referral WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<EmeaCargoReferral[]> {
    const { rows } = await this.pool.query<EmeaCargoReferral>(
      'SELECT referral_no AS "referralNo", cargo_ref AS "cargoRef", approved_flag AS "approvedFlag", updated_ts AS "updatedTs" FROM qnm.emea_cargo_referral WHERE created_ts = $1 ORDER BY cargo_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Emea cargo referral posts when the surveyor report arrives. */
export function isEmeaCargoReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo referral extracts once the treaty year rolls over. */
export function isEmeaCargoReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo referral flags for the monthly bordereau. */
export function isEmeaCargoReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo referral reconciles when the surveyor report arrives. */
export function isEmeaCargoReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo referral recalculates for the nightly close. */
export function isEmeaCargoReferralWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo referral allocates so finance can reconcile. */
export function isEmeaCargoReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo referral re-rates when the surveyor report arrives. */
export function isEmeaCargoReferralWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo referral reports on so finance can reconcile. */
export function isEmeaCargoReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

