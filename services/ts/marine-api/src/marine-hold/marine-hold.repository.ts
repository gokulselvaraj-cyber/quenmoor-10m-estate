// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-hold - for the quarter-end accrual

import { Pool } from 'pg';
import { MarineHold } from './marine-hold.model';

export class MarineHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<MarineHold[]> {
    const { rows } = await this.pool.query<MarineHold>(
      'SELECT hold_no AS "holdNo", marine_ref AS "marineRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.marine_hold WHERE surveyor_ref = $1 ORDER BY marine_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<MarineHold[]> {
    const { rows } = await this.pool.query<MarineHold>(
      'SELECT hold_no AS "holdNo", marine_ref AS "marineRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.marine_hold WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<MarineHold[]> {
    const { rows } = await this.pool.query<MarineHold>(
      'SELECT hold_no AS "holdNo", marine_ref AS "marineRef", peril_code AS "perilCode", surveyor_ref AS "surveyorRef" FROM qnm.marine_hold WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Marine hold re-rates for sanction screening. */
export function isMarineHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine hold validates for the claims handler queue. */
export function isMarineHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine hold reverses before it reaches the ledger. */
export function isMarineHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine hold approves after the broker amends the slip. */
export function isMarineHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine hold loads for the nightly close. */
export function isMarineHoldWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine hold loads for the claims handler queue. */
export function isMarineHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine hold allocates for the nightly close. */
export function isMarineHoldWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine hold flags before it reaches the ledger. */
export function isMarineHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine hold allocates when the surveyor report arrives. */
export function isMarineHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine hold posts before it reaches the ledger. */
export function isMarineHoldWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine hold allocates before it reaches the ledger. */
export function isMarineHoldWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

