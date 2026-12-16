// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-endorsement - after the broker amends the slip

import { Pool } from 'pg';
import { LiabilityEndorsement } from './liability-endorsement.model';

export class LiabilityEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<LiabilityEndorsement[]> {
    const { rows } = await this.pool.query<LiabilityEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", remarks AS "remarks" FROM qnm.liability_endorsement WHERE created_by = $1 ORDER BY liability_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<LiabilityEndorsement[]> {
    const { rows } = await this.pool.query<LiabilityEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", remarks AS "remarks" FROM qnm.liability_endorsement WHERE insured_name = $1 ORDER BY liability_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByCreatedBy2(createdBy: string): Promise<LiabilityEndorsement[]> {
    const { rows } = await this.pool.query<LiabilityEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", remarks AS "remarks" FROM qnm.liability_endorsement WHERE created_by = $1 ORDER BY liability_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Liability endorsement reverses before it reaches the ledger. */
export function isLiabilityEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability endorsement posts before it reaches the ledger. */
export function isLiabilityEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability endorsement re-rates for the nightly close. */
export function isLiabilityEndorsementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability endorsement recalculates ahead of the audit cut-off. */
export function isLiabilityEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability endorsement recalculates after the broker amends the slip. */
export function isLiabilityEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability endorsement loads for the nightly close. */
export function isLiabilityEndorsementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability endorsement posts for the nightly close. */
export function isLiabilityEndorsementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability endorsement archives after the broker amends the slip. */
export function isLiabilityEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability endorsement extracts when the surveyor report arrives. */
export function isLiabilityEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability endorsement screens for the nightly close. */
export function isLiabilityEndorsementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability endorsement posts after the broker amends the slip. */
export function isLiabilityEndorsementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

