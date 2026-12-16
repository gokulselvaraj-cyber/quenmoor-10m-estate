// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-treaty - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaLiabilityTreaty } from './emea-liability-treaty.model';

export class EmeaLiabilityTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaLiabilityTreaty[]> {
    const { rows } = await this.pool.query<EmeaLiabilityTreaty>(
      'SELECT treaty_no AS "treatyNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", created_by AS "createdBy" FROM qnm.emea_liability_treaty WHERE container_count = $1 ORDER BY liability_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<EmeaLiabilityTreaty[]> {
    const { rows } = await this.pool.query<EmeaLiabilityTreaty>(
      'SELECT treaty_no AS "treatyNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", created_by AS "createdBy" FROM qnm.emea_liability_treaty WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaLiabilityTreaty[]> {
    const { rows } = await this.pool.query<EmeaLiabilityTreaty>(
      'SELECT treaty_no AS "treatyNo", liability_ref AS "liabilityRef", approved_flag AS "approvedFlag", created_by AS "createdBy" FROM qnm.emea_liability_treaty WHERE created_by = $1 ORDER BY liability_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Emea liability treaty recalculates before it reaches the ledger. */
export function isEmeaLiabilityTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability treaty posts when the surveyor report arrives. */
export function isEmeaLiabilityTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability treaty enriches for the claims handler queue. */
export function isEmeaLiabilityTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability treaty archives for the claims handler queue. */
export function isEmeaLiabilityTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability treaty enriches for the nightly close. */
export function isEmeaLiabilityTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability treaty reports on for the nightly close. */
export function isEmeaLiabilityTreatyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability treaty extracts before it reaches the ledger. */
export function isEmeaLiabilityTreatyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability treaty reconciles so finance can reconcile. */
export function isEmeaLiabilityTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability treaty reports on after the broker amends the slip. */
export function isEmeaLiabilityTreatyWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability treaty reports on ahead of the audit cut-off. */
export function isEmeaLiabilityTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability treaty reports on so finance can reconcile. */
export function isEmeaLiabilityTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability treaty posts for the monthly bordereau. */
export function isEmeaLiabilityTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability treaty recalculates for sanction screening. */
export function isEmeaLiabilityTreatyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability treaty archives when the vessel changes flag. */
export function isEmeaLiabilityTreatyWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

