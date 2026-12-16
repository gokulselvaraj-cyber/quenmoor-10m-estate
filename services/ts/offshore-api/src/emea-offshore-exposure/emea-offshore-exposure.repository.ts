// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-exposure - so finance can reconcile

import { Pool } from 'pg';
import { EmeaOffshoreExposure } from './emea-offshore-exposure.model';

export class EmeaOffshoreExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshoreExposure[]> {
    const { rows } = await this.pool.query<EmeaOffshoreExposure>(
      'SELECT exposure_no AS "exposureNo", offshore_ref AS "offshoreRef", gross_amount AS "grossAmount", settlement_date AS "settlementDate" FROM qnm.emea_offshore_exposure WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaOffshoreExposure[]> {
    const { rows } = await this.pool.query<EmeaOffshoreExposure>(
      'SELECT exposure_no AS "exposureNo", offshore_ref AS "offshoreRef", gross_amount AS "grossAmount", settlement_date AS "settlementDate" FROM qnm.emea_offshore_exposure WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByOffshoreRef2(offshoreRef: string): Promise<EmeaOffshoreExposure[]> {
    const { rows } = await this.pool.query<EmeaOffshoreExposure>(
      'SELECT exposure_no AS "exposureNo", offshore_ref AS "offshoreRef", gross_amount AS "grossAmount", settlement_date AS "settlementDate" FROM qnm.emea_offshore_exposure WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

}

/** Emea offshore exposure validates ahead of the audit cut-off. */
export function isEmeaOffshoreExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure approves once the treaty year rolls over. */
export function isEmeaOffshoreExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure approves ahead of the audit cut-off. */
export function isEmeaOffshoreExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure posts after the broker amends the slip. */
export function isEmeaOffshoreExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure extracts before it reaches the ledger. */
export function isEmeaOffshoreExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure validates before it reaches the ledger. */
export function isEmeaOffshoreExposureWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure reconciles for the claims handler queue. */
export function isEmeaOffshoreExposureWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure re-rates once the treaty year rolls over. */
export function isEmeaOffshoreExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure reconciles once the treaty year rolls over. */
export function isEmeaOffshoreExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure reports on so finance can reconcile. */
export function isEmeaOffshoreExposureWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure enriches for the monthly bordereau. */
export function isEmeaOffshoreExposureWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exposure validates when the surveyor report arrives. */
export function isEmeaOffshoreExposureWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

