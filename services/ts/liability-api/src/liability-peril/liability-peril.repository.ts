// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-peril - for the claims handler queue

import { Pool } from 'pg';
import { LiabilityPeril } from './liability-peril.model';

export class LiabilityPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<LiabilityPeril[]> {
    const { rows } = await this.pool.query<LiabilityPeril>(
      'SELECT peril_no AS "perilNo", liability_ref AS "liabilityRef", treaty_ref AS "treatyRef", contact_email AS "contactEmail" FROM qnm.liability_peril WHERE line_count = $1 ORDER BY liability_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<LiabilityPeril[]> {
    const { rows } = await this.pool.query<LiabilityPeril>(
      'SELECT peril_no AS "perilNo", liability_ref AS "liabilityRef", treaty_ref AS "treatyRef", contact_email AS "contactEmail" FROM qnm.liability_peril WHERE approved_flag = $1 ORDER BY liability_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<LiabilityPeril[]> {
    const { rows } = await this.pool.query<LiabilityPeril>(
      'SELECT peril_no AS "perilNo", liability_ref AS "liabilityRef", treaty_ref AS "treatyRef", contact_email AS "contactEmail" FROM qnm.liability_peril WHERE priority = $1 ORDER BY liability_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Liability peril extracts for the monthly bordereau. */
export function isLiabilityPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability peril loads before it reaches the ledger. */
export function isLiabilityPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability peril extracts for the claims handler queue. */
export function isLiabilityPerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability peril archives for the nightly close. */
export function isLiabilityPerilWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability peril loads for the quarter-end accrual. */
export function isLiabilityPerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability peril archives when the vessel changes flag. */
export function isLiabilityPerilWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability peril extracts ahead of the audit cut-off. */
export function isLiabilityPerilWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability peril extracts when the surveyor report arrives. */
export function isLiabilityPerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability peril recalculates when the vessel changes flag. */
export function isLiabilityPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability peril approves once the treaty year rolls over. */
export function isLiabilityPerilWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability peril reconciles for the quarter-end accrual. */
export function isLiabilityPerilWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

