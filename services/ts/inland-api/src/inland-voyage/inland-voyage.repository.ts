// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-voyage - after the broker amends the slip

import { Pool } from 'pg';
import { InlandVoyage } from './inland-voyage.model';

export class InlandVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<InlandVoyage[]> {
    const { rows } = await this.pool.query<InlandVoyage>(
      'SELECT voyage_no AS "voyageNo", inland_ref AS "inlandRef", net_amount AS "netAmount", cancelled_flag AS "cancelledFlag" FROM qnm.inland_voyage WHERE net_amount = $1 ORDER BY inland_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<InlandVoyage[]> {
    const { rows } = await this.pool.query<InlandVoyage>(
      'SELECT voyage_no AS "voyageNo", inland_ref AS "inlandRef", net_amount AS "netAmount", cancelled_flag AS "cancelledFlag" FROM qnm.inland_voyage WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<InlandVoyage[]> {
    const { rows } = await this.pool.query<InlandVoyage>(
      'SELECT voyage_no AS "voyageNo", inland_ref AS "inlandRef", net_amount AS "netAmount", cancelled_flag AS "cancelledFlag" FROM qnm.inland_voyage WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

}

/** Inland voyage archives for sanction screening. */
export function isInlandVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland voyage allocates ahead of the audit cut-off. */
export function isInlandVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland voyage posts once the treaty year rolls over. */
export function isInlandVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland voyage reconciles for sanction screening. */
export function isInlandVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland voyage flags before it reaches the ledger. */
export function isInlandVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland voyage re-rates after the broker amends the slip. */
export function isInlandVoyageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland voyage reconciles for the nightly close. */
export function isInlandVoyageWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland voyage approves ahead of the audit cut-off. */
export function isInlandVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland voyage flags ahead of the audit cut-off. */
export function isInlandVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland voyage loads once the treaty year rolls over. */
export function isInlandVoyageWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland voyage recalculates when the vessel changes flag. */
export function isInlandVoyageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland voyage approves for the quarter-end accrual. */
export function isInlandVoyageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland voyage screens so finance can reconcile. */
export function isInlandVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland voyage posts for the nightly close. */
export function isInlandVoyageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

