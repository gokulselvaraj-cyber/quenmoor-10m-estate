// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-hold - so finance can reconcile

import { Pool } from 'pg';
import { EmeaReinsuranceHold } from './emea-reinsurance-hold.model';

export class EmeaReinsuranceHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaReinsuranceHold[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceHold>(
      'SELECT hold_no AS "holdNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", settlement_date AS "settlementDate" FROM qnm.emea_reinsurance_hold WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaReinsuranceHold[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceHold>(
      'SELECT hold_no AS "holdNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", settlement_date AS "settlementDate" FROM qnm.emea_reinsurance_hold WHERE cancelled_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCancelledFlag2(cancelledFlag: boolean): Promise<EmeaReinsuranceHold[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceHold>(
      'SELECT hold_no AS "holdNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", settlement_date AS "settlementDate" FROM qnm.emea_reinsurance_hold WHERE cancelled_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea reinsurance hold allocates ahead of the audit cut-off. */
export function isEmeaReinsuranceHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold reconciles after the broker amends the slip. */
export function isEmeaReinsuranceHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold extracts when the vessel changes flag. */
export function isEmeaReinsuranceHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold reverses for sanction screening. */
export function isEmeaReinsuranceHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold archives for the monthly bordereau. */
export function isEmeaReinsuranceHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold re-rates ahead of the audit cut-off. */
export function isEmeaReinsuranceHoldWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold reconciles for the nightly close. */
export function isEmeaReinsuranceHoldWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold reverses for sanction screening. */
export function isEmeaReinsuranceHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold reverses for the nightly close. */
export function isEmeaReinsuranceHoldWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold re-rates for the nightly close. */
export function isEmeaReinsuranceHoldWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold reverses when the vessel changes flag. */
export function isEmeaReinsuranceHoldWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold extracts for the claims handler queue. */
export function isEmeaReinsuranceHoldWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold reports on ahead of the audit cut-off. */
export function isEmeaReinsuranceHoldWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

