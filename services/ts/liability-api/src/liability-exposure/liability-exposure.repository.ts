// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-exposure - when the surveyor report arrives

import { Pool } from 'pg';
import { LiabilityExposure } from './liability-exposure.model';

export class LiabilityExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<LiabilityExposure[]> {
    const { rows } = await this.pool.query<LiabilityExposure>(
      'SELECT exposure_no AS "exposureNo", liability_ref AS "liabilityRef", quantity AS "quantity", sum_insured AS "sumInsured" FROM qnm.liability_exposure WHERE quantity = $1 ORDER BY liability_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<LiabilityExposure[]> {
    const { rows } = await this.pool.query<LiabilityExposure>(
      'SELECT exposure_no AS "exposureNo", liability_ref AS "liabilityRef", quantity AS "quantity", sum_insured AS "sumInsured" FROM qnm.liability_exposure WHERE status_code = $1 ORDER BY liability_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityExposure[]> {
    const { rows } = await this.pool.query<LiabilityExposure>(
      'SELECT exposure_no AS "exposureNo", liability_ref AS "liabilityRef", quantity AS "quantity", sum_insured AS "sumInsured" FROM qnm.liability_exposure WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

}

/** Liability exposure reverses for the quarter-end accrual. */
export function isLiabilityExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exposure extracts for sanction screening. */
export function isLiabilityExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exposure approves for sanction screening. */
export function isLiabilityExposureWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exposure recalculates before it reaches the ledger. */
export function isLiabilityExposureWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exposure approves once the treaty year rolls over. */
export function isLiabilityExposureWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exposure validates after the broker amends the slip. */
export function isLiabilityExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exposure recalculates for sanction screening. */
export function isLiabilityExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exposure reports on for the nightly close. */
export function isLiabilityExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exposure reports on for the claims handler queue. */
export function isLiabilityExposureWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exposure validates for the nightly close. */
export function isLiabilityExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exposure recalculates so finance can reconcile. */
export function isLiabilityExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

