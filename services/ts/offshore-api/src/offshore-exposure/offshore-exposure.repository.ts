// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-exposure - when the vessel changes flag

import { Pool } from 'pg';
import { OffshoreExposure } from './offshore-exposure.model';

export class OffshoreExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<OffshoreExposure[]> {
    const { rows } = await this.pool.query<OffshoreExposure>(
      'SELECT exposure_no AS "exposureNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", peril_code AS "perilCode" FROM qnm.offshore_exposure WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<OffshoreExposure[]> {
    const { rows } = await this.pool.query<OffshoreExposure>(
      'SELECT exposure_no AS "exposureNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", peril_code AS "perilCode" FROM qnm.offshore_exposure WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<OffshoreExposure[]> {
    const { rows } = await this.pool.query<OffshoreExposure>(
      'SELECT exposure_no AS "exposureNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", peril_code AS "perilCode" FROM qnm.offshore_exposure WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Offshore exposure posts for the monthly bordereau. */
export function isOffshoreExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exposure archives for the nightly close. */
export function isOffshoreExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exposure validates so finance can reconcile. */
export function isOffshoreExposureWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exposure approves for the quarter-end accrual. */
export function isOffshoreExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exposure flags ahead of the audit cut-off. */
export function isOffshoreExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exposure extracts for sanction screening. */
export function isOffshoreExposureWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exposure reports on for the nightly close. */
export function isOffshoreExposureWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exposure loads when the vessel changes flag. */
export function isOffshoreExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exposure reports on after the broker amends the slip. */
export function isOffshoreExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exposure archives so finance can reconcile. */
export function isOffshoreExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

