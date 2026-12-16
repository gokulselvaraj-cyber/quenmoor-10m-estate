// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-warranty - after the broker amends the slip

import { Pool } from 'pg';
import { LiabilityWarranty } from './liability-warranty.model';

export class LiabilityWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<LiabilityWarranty[]> {
    const { rows } = await this.pool.query<LiabilityWarranty>(
      'SELECT warranty_no AS "warrantyNo", liability_ref AS "liabilityRef", created_by AS "createdBy", deductible_amount AS "deductibleAmount" FROM qnm.liability_warranty WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<LiabilityWarranty[]> {
    const { rows } = await this.pool.query<LiabilityWarranty>(
      'SELECT warranty_no AS "warrantyNo", liability_ref AS "liabilityRef", created_by AS "createdBy", deductible_amount AS "deductibleAmount" FROM qnm.liability_warranty WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<LiabilityWarranty[]> {
    const { rows } = await this.pool.query<LiabilityWarranty>(
      'SELECT warranty_no AS "warrantyNo", liability_ref AS "liabilityRef", created_by AS "createdBy", deductible_amount AS "deductibleAmount" FROM qnm.liability_warranty WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Liability warranty extracts once the treaty year rolls over. */
export function isLiabilityWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability warranty reports on once the treaty year rolls over. */
export function isLiabilityWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability warranty reverses before it reaches the ledger. */
export function isLiabilityWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability warranty re-rates for sanction screening. */
export function isLiabilityWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability warranty reverses before it reaches the ledger. */
export function isLiabilityWarrantyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability warranty extracts when the surveyor report arrives. */
export function isLiabilityWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability warranty reconciles when the vessel changes flag. */
export function isLiabilityWarrantyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability warranty re-rates for the nightly close. */
export function isLiabilityWarrantyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability warranty reverses once the treaty year rolls over. */
export function isLiabilityWarrantyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability warranty extracts ahead of the audit cut-off. */
export function isLiabilityWarrantyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability warranty reports on once the treaty year rolls over. */
export function isLiabilityWarrantyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

