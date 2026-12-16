// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-allocation - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaCargoAllocation } from './emea-cargo-allocation.model';

export class EmeaCargoAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByAllocationNo(allocationNo: string): Promise<EmeaCargoAllocation[]> {
    const { rows } = await this.pool.query<EmeaCargoAllocation>(
      'SELECT allocation_no AS "allocationNo", cargo_ref AS "cargoRef", status_code AS "statusCode", rate_pct AS "ratePct" FROM qnm.emea_cargo_allocation WHERE allocation_no = $1 ORDER BY cargo_ref LIMIT 500',
      [allocationNo],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaCargoAllocation[]> {
    const { rows } = await this.pool.query<EmeaCargoAllocation>(
      'SELECT allocation_no AS "allocationNo", cargo_ref AS "cargoRef", status_code AS "statusCode", rate_pct AS "ratePct" FROM qnm.emea_cargo_allocation WHERE container_count = $1 ORDER BY cargo_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaCargoAllocation[]> {
    const { rows } = await this.pool.query<EmeaCargoAllocation>(
      'SELECT allocation_no AS "allocationNo", cargo_ref AS "cargoRef", status_code AS "statusCode", rate_pct AS "ratePct" FROM qnm.emea_cargo_allocation WHERE status_code = $1 ORDER BY cargo_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Emea cargo allocation extracts for the nightly close. */
export function isEmeaCargoAllocationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation approves for sanction screening. */
export function isEmeaCargoAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation re-rates for the claims handler queue. */
export function isEmeaCargoAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation extracts for the claims handler queue. */
export function isEmeaCargoAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation re-rates for sanction screening. */
export function isEmeaCargoAllocationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation validates when the surveyor report arrives. */
export function isEmeaCargoAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation posts for the quarter-end accrual. */
export function isEmeaCargoAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo allocation extracts before it reaches the ledger. */
export function isEmeaCargoAllocationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

