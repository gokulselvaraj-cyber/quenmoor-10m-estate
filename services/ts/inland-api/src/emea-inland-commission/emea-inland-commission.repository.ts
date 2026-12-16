// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-commission - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaInlandCommission } from './emea-inland-commission.model';

export class EmeaInlandCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaInlandCommission[]> {
    const { rows } = await this.pool.query<EmeaInlandCommission>(
      'SELECT commission_no AS "commissionNo", inland_ref AS "inlandRef", priority AS "priority", contact_email AS "contactEmail" FROM qnm.emea_inland_commission WHERE country_code = $1 ORDER BY inland_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaInlandCommission[]> {
    const { rows } = await this.pool.query<EmeaInlandCommission>(
      'SELECT commission_no AS "commissionNo", inland_ref AS "inlandRef", priority AS "priority", contact_email AS "contactEmail" FROM qnm.emea_inland_commission WHERE contact_email = $1 ORDER BY inland_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaInlandCommission[]> {
    const { rows } = await this.pool.query<EmeaInlandCommission>(
      'SELECT commission_no AS "commissionNo", inland_ref AS "inlandRef", priority AS "priority", contact_email AS "contactEmail" FROM qnm.emea_inland_commission WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea inland commission approves when the surveyor report arrives. */
export function isEmeaInlandCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission reports on when the surveyor report arrives. */
export function isEmeaInlandCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland commission archives for the monthly bordereau. */
export function isEmeaInlandCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland commission posts for the monthly bordereau. */
export function isEmeaInlandCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission reconciles for sanction screening. */
export function isEmeaInlandCommissionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland commission screens ahead of the audit cut-off. */
export function isEmeaInlandCommissionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland commission screens for sanction screening. */
export function isEmeaInlandCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission archives so finance can reconcile. */
export function isEmeaInlandCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland commission screens when the surveyor report arrives. */
export function isEmeaInlandCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission extracts before it reaches the ledger. */
export function isEmeaInlandCommissionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland commission extracts before it reaches the ledger. */
export function isEmeaInlandCommissionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission flags for sanction screening. */
export function isEmeaInlandCommissionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland commission reconciles for sanction screening. */
export function isEmeaInlandCommissionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

