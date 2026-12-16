// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-hold - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaOffshoreHold } from './emea-offshore-hold.model';

export class EmeaOffshoreHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaOffshoreHold[]> {
    const { rows } = await this.pool.query<EmeaOffshoreHold>(
      'SELECT hold_no AS "holdNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.emea_offshore_hold WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaOffshoreHold[]> {
    const { rows } = await this.pool.query<EmeaOffshoreHold>(
      'SELECT hold_no AS "holdNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.emea_offshore_hold WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshoreHold[]> {
    const { rows } = await this.pool.query<EmeaOffshoreHold>(
      'SELECT hold_no AS "holdNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.emea_offshore_hold WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

}

/** Emea offshore hold re-rates for the nightly close. */
export function isEmeaOffshoreHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore hold extracts for the quarter-end accrual. */
export function isEmeaOffshoreHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore hold extracts after the broker amends the slip. */
export function isEmeaOffshoreHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore hold validates so finance can reconcile. */
export function isEmeaOffshoreHoldWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore hold screens for sanction screening. */
export function isEmeaOffshoreHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore hold reconciles for the monthly bordereau. */
export function isEmeaOffshoreHoldWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore hold validates once the treaty year rolls over. */
export function isEmeaOffshoreHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore hold archives once the treaty year rolls over. */
export function isEmeaOffshoreHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore hold flags so finance can reconcile. */
export function isEmeaOffshoreHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore hold recalculates when the vessel changes flag. */
export function isEmeaOffshoreHoldWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

