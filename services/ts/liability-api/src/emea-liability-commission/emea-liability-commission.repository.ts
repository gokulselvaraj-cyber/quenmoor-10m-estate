// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-commission - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaLiabilityCommission } from './emea-liability-commission.model';

export class EmeaLiabilityCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaLiabilityCommission[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCommission>(
      'SELECT commission_no AS "commissionNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", reserve_amount AS "reserveAmount" FROM qnm.emea_liability_commission WHERE remarks = $1 ORDER BY liability_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaLiabilityCommission[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCommission>(
      'SELECT commission_no AS "commissionNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", reserve_amount AS "reserveAmount" FROM qnm.emea_liability_commission WHERE currency_code = $1 ORDER BY liability_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaLiabilityCommission[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCommission>(
      'SELECT commission_no AS "commissionNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", reserve_amount AS "reserveAmount" FROM qnm.emea_liability_commission WHERE container_count = $1 ORDER BY liability_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Emea liability commission loads for the monthly bordereau. */
export function isEmeaLiabilityCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability commission extracts for sanction screening. */
export function isEmeaLiabilityCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability commission flags before it reaches the ledger. */
export function isEmeaLiabilityCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability commission recalculates ahead of the audit cut-off. */
export function isEmeaLiabilityCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability commission archives ahead of the audit cut-off. */
export function isEmeaLiabilityCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability commission flags when the vessel changes flag. */
export function isEmeaLiabilityCommissionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability commission screens once the treaty year rolls over. */
export function isEmeaLiabilityCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability commission re-rates when the surveyor report arrives. */
export function isEmeaLiabilityCommissionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability commission validates when the vessel changes flag. */
export function isEmeaLiabilityCommissionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

