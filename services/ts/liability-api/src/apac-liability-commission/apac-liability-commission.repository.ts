// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-commission - when the vessel changes flag

import { Pool } from 'pg';
import { ApacLiabilityCommission } from './apac-liability-commission.model';

export class ApacLiabilityCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<ApacLiabilityCommission[]> {
    const { rows } = await this.pool.query<ApacLiabilityCommission>(
      'SELECT commission_no AS "commissionNo", liability_ref AS "liabilityRef", contact_email AS "contactEmail", gross_amount AS "grossAmount" FROM qnm.apac_liability_commission WHERE tax_amount = $1 ORDER BY liability_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacLiabilityCommission[]> {
    const { rows } = await this.pool.query<ApacLiabilityCommission>(
      'SELECT commission_no AS "commissionNo", liability_ref AS "liabilityRef", contact_email AS "contactEmail", gross_amount AS "grossAmount" FROM qnm.apac_liability_commission WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacLiabilityCommission[]> {
    const { rows } = await this.pool.query<ApacLiabilityCommission>(
      'SELECT commission_no AS "commissionNo", liability_ref AS "liabilityRef", contact_email AS "contactEmail", gross_amount AS "grossAmount" FROM qnm.apac_liability_commission WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac liability commission reverses for the claims handler queue. */
export function isApacLiabilityCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability commission extracts for the quarter-end accrual. */
export function isApacLiabilityCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission reconciles once the treaty year rolls over. */
export function isApacLiabilityCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability commission extracts for the monthly bordereau. */
export function isApacLiabilityCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission allocates for sanction screening. */
export function isApacLiabilityCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability commission reports on for the claims handler queue. */
export function isApacLiabilityCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission flags for the nightly close. */
export function isApacLiabilityCommissionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission reports on when the vessel changes flag. */
export function isApacLiabilityCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability commission reports on before it reaches the ledger. */
export function isApacLiabilityCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability commission extracts for the nightly close. */
export function isApacLiabilityCommissionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability commission screens when the surveyor report arrives. */
export function isApacLiabilityCommissionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

