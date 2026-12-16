// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-exposure - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacLiabilityExposure } from './apac-liability-exposure.model';

export class ApacLiabilityExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByExposureNo(exposureNo: string): Promise<ApacLiabilityExposure[]> {
    const { rows } = await this.pool.query<ApacLiabilityExposure>(
      'SELECT exposure_no AS "exposureNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", vessel_name AS "vesselName" FROM qnm.apac_liability_exposure WHERE exposure_no = $1 ORDER BY liability_ref LIMIT 500',
      [exposureNo],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<ApacLiabilityExposure[]> {
    const { rows } = await this.pool.query<ApacLiabilityExposure>(
      'SELECT exposure_no AS "exposureNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", vessel_name AS "vesselName" FROM qnm.apac_liability_exposure WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacLiabilityExposure[]> {
    const { rows } = await this.pool.query<ApacLiabilityExposure>(
      'SELECT exposure_no AS "exposureNo", liability_ref AS "liabilityRef", rate_pct AS "ratePct", vessel_name AS "vesselName" FROM qnm.apac_liability_exposure WHERE contact_email = $1 ORDER BY liability_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Apac liability exposure reverses ahead of the audit cut-off. */
export function isApacLiabilityExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability exposure recalculates ahead of the audit cut-off. */
export function isApacLiabilityExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability exposure allocates after the broker amends the slip. */
export function isApacLiabilityExposureWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability exposure reports on before it reaches the ledger. */
export function isApacLiabilityExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability exposure extracts after the broker amends the slip. */
export function isApacLiabilityExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability exposure enriches ahead of the audit cut-off. */
export function isApacLiabilityExposureWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability exposure validates for the quarter-end accrual. */
export function isApacLiabilityExposureWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability exposure flags for the monthly bordereau. */
export function isApacLiabilityExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability exposure enriches ahead of the audit cut-off. */
export function isApacLiabilityExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability exposure archives when the surveyor report arrives. */
export function isApacLiabilityExposureWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability exposure extracts once the treaty year rolls over. */
export function isApacLiabilityExposureWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability exposure allocates after the broker amends the slip. */
export function isApacLiabilityExposureWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

