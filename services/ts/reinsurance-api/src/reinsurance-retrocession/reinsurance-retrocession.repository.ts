// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-retrocession - when the vessel changes flag

import { Pool } from 'pg';
import { ReinsuranceRetrocession } from './reinsurance-retrocession.model';

export class ReinsuranceRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<ReinsuranceRetrocession[]> {
    const { rows } = await this.pool.query<ReinsuranceRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", reinsurance_ref AS "reinsuranceRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.reinsurance_retrocession WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ReinsuranceRetrocession[]> {
    const { rows } = await this.pool.query<ReinsuranceRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", reinsurance_ref AS "reinsuranceRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.reinsurance_retrocession WHERE voyage_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ReinsuranceRetrocession[]> {
    const { rows } = await this.pool.query<ReinsuranceRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", reinsurance_ref AS "reinsuranceRef", insured_name AS "insuredName", net_amount AS "netAmount" FROM qnm.reinsurance_retrocession WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Reinsurance retrocession allocates for the claims handler queue. */
export function isReinsuranceRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession reverses when the vessel changes flag. */
export function isReinsuranceRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession allocates for the quarter-end accrual. */
export function isReinsuranceRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession reconciles for the claims handler queue. */
export function isReinsuranceRetrocessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession posts for the monthly bordereau. */
export function isReinsuranceRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession approves before it reaches the ledger. */
export function isReinsuranceRetrocessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession recalculates so finance can reconcile. */
export function isReinsuranceRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession approves after the broker amends the slip. */
export function isReinsuranceRetrocessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession approves for the monthly bordereau. */
export function isReinsuranceRetrocessionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession extracts for the claims handler queue. */
export function isReinsuranceRetrocessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance retrocession approves ahead of the audit cut-off. */
export function isReinsuranceRetrocessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

