// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-cession - for the monthly bordereau

import { Pool } from 'pg';
import { ApacLiabilityCession } from './apac-liability-cession.model';

export class ApacLiabilityCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacLiabilityCession[]> {
    const { rows } = await this.pool.query<ApacLiabilityCession>(
      'SELECT cession_no AS "cessionNo", liability_ref AS "liabilityRef", remarks AS "remarks", line_count AS "lineCount" FROM qnm.apac_liability_cession WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacLiabilityCession[]> {
    const { rows } = await this.pool.query<ApacLiabilityCession>(
      'SELECT cession_no AS "cessionNo", liability_ref AS "liabilityRef", remarks AS "remarks", line_count AS "lineCount" FROM qnm.apac_liability_cession WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacLiabilityCession[]> {
    const { rows } = await this.pool.query<ApacLiabilityCession>(
      'SELECT cession_no AS "cessionNo", liability_ref AS "liabilityRef", remarks AS "remarks", line_count AS "lineCount" FROM qnm.apac_liability_cession WHERE remarks = $1 ORDER BY liability_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Apac liability cession archives for the monthly bordereau. */
export function isApacLiabilityCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession extracts for the monthly bordereau. */
export function isApacLiabilityCessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession validates for the claims handler queue. */
export function isApacLiabilityCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession re-rates ahead of the audit cut-off. */
export function isApacLiabilityCessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession validates so finance can reconcile. */
export function isApacLiabilityCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability cession validates for the claims handler queue. */
export function isApacLiabilityCessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession reverses before it reaches the ledger. */
export function isApacLiabilityCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability cession validates for sanction screening. */
export function isApacLiabilityCessionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession allocates when the surveyor report arrives. */
export function isApacLiabilityCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession approves for the monthly bordereau. */
export function isApacLiabilityCessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability cession recalculates ahead of the audit cut-off. */
export function isApacLiabilityCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability cession posts so finance can reconcile. */
export function isApacLiabilityCessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

