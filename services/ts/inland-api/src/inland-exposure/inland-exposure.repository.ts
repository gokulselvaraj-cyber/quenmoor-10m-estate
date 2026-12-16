// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-exposure - when the surveyor report arrives

import { Pool } from 'pg';
import { InlandExposure } from './inland-exposure.model';

export class InlandExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<InlandExposure[]> {
    const { rows } = await this.pool.query<InlandExposure>(
      'SELECT exposure_no AS "exposureNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", contact_email AS "contactEmail" FROM qnm.inland_exposure WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<InlandExposure[]> {
    const { rows } = await this.pool.query<InlandExposure>(
      'SELECT exposure_no AS "exposureNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", contact_email AS "contactEmail" FROM qnm.inland_exposure WHERE created_ts = $1 ORDER BY inland_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByPerilCode2(perilCode: string): Promise<InlandExposure[]> {
    const { rows } = await this.pool.query<InlandExposure>(
      'SELECT exposure_no AS "exposureNo", inland_ref AS "inlandRef", reserve_amount AS "reserveAmount", contact_email AS "contactEmail" FROM qnm.inland_exposure WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Inland exposure posts once the treaty year rolls over. */
export function isInlandExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure flags for sanction screening. */
export function isInlandExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exposure validates when the vessel changes flag. */
export function isInlandExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland exposure enriches for the nightly close. */
export function isInlandExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exposure loads so finance can reconcile. */
export function isInlandExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure recalculates ahead of the audit cut-off. */
export function isInlandExposureWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exposure posts for sanction screening. */
export function isInlandExposureWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure posts for the quarter-end accrual. */
export function isInlandExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland exposure screens for the nightly close. */
export function isInlandExposureWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland exposure recalculates before it reaches the ledger. */
export function isInlandExposureWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland exposure allocates for the claims handler queue. */
export function isInlandExposureWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland exposure extracts so finance can reconcile. */
export function isInlandExposureWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

