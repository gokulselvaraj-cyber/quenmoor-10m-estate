// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-recovery - for the claims handler queue

import { Pool } from 'pg';
import { InlandRecovery } from './inland-recovery.model';

export class InlandRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<InlandRecovery[]> {
    const { rows } = await this.pool.query<InlandRecovery>(
      'SELECT recovery_no AS "recoveryNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", country_code AS "countryCode" FROM qnm.inland_recovery WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<InlandRecovery[]> {
    const { rows } = await this.pool.query<InlandRecovery>(
      'SELECT recovery_no AS "recoveryNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", country_code AS "countryCode" FROM qnm.inland_recovery WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<InlandRecovery[]> {
    const { rows } = await this.pool.query<InlandRecovery>(
      'SELECT recovery_no AS "recoveryNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", country_code AS "countryCode" FROM qnm.inland_recovery WHERE remarks = $1 ORDER BY inland_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Inland recovery recalculates when the surveyor report arrives. */
export function isInlandRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

