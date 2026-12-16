// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-endorsement - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaMarineEndorsement } from './emea-marine-endorsement.model';

export class EmeaMarineEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaMarineEndorsement[]> {
    const { rows } = await this.pool.query<EmeaMarineEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", lien_flag AS "lienFlag" FROM qnm.emea_marine_endorsement WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByVoyageRef2(voyageRef: string): Promise<EmeaMarineEndorsement[]> {
    const { rows } = await this.pool.query<EmeaMarineEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", lien_flag AS "lienFlag" FROM qnm.emea_marine_endorsement WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaMarineEndorsement[]> {
    const { rows } = await this.pool.query<EmeaMarineEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", marine_ref AS "marineRef", treaty_ref AS "treatyRef", lien_flag AS "lienFlag" FROM qnm.emea_marine_endorsement WHERE approved_flag = $1 ORDER BY marine_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea marine endorsement reverses once the treaty year rolls over. */
export function isEmeaMarineEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement reports on for the quarter-end accrual. */
export function isEmeaMarineEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement re-rates ahead of the audit cut-off. */
export function isEmeaMarineEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement validates when the vessel changes flag. */
export function isEmeaMarineEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement recalculates before it reaches the ledger. */
export function isEmeaMarineEndorsementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement re-rates once the treaty year rolls over. */
export function isEmeaMarineEndorsementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement approves before it reaches the ledger. */
export function isEmeaMarineEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine endorsement archives for the nightly close. */
export function isEmeaMarineEndorsementWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

