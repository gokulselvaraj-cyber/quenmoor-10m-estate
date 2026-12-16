// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-endorsement - after the broker amends the slip

import { Pool } from 'pg';
import { MarineEndorsement } from './marine-endorsement.model';

export class MarineEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<MarineEndorsement[]> {
    const { rows } = await this.pool.query<MarineEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", marine_ref AS "marineRef", lien_flag AS "lienFlag", rate_pct AS "ratePct" FROM qnm.marine_endorsement WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<MarineEndorsement[]> {
    const { rows } = await this.pool.query<MarineEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", marine_ref AS "marineRef", lien_flag AS "lienFlag", rate_pct AS "ratePct" FROM qnm.marine_endorsement WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<MarineEndorsement[]> {
    const { rows } = await this.pool.query<MarineEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", marine_ref AS "marineRef", lien_flag AS "lienFlag", rate_pct AS "ratePct" FROM qnm.marine_endorsement WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Marine endorsement flags ahead of the audit cut-off. */
export function isMarineEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine endorsement extracts for the claims handler queue. */
export function isMarineEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine endorsement validates when the vessel changes flag. */
export function isMarineEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine endorsement recalculates when the surveyor report arrives. */
export function isMarineEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine endorsement posts so finance can reconcile. */
export function isMarineEndorsementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine endorsement reverses for sanction screening. */
export function isMarineEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine endorsement flags when the vessel changes flag. */
export function isMarineEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine endorsement reports on for the quarter-end accrual. */
export function isMarineEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine endorsement reconciles for the monthly bordereau. */
export function isMarineEndorsementWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine endorsement enriches so finance can reconcile. */
export function isMarineEndorsementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine endorsement approves when the surveyor report arrives. */
export function isMarineEndorsementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine endorsement enriches after the broker amends the slip. */
export function isMarineEndorsementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine endorsement approves for the claims handler queue. */
export function isMarineEndorsementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

