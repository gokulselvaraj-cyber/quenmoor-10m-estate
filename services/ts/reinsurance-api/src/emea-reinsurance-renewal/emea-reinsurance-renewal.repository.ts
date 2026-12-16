// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-renewal - for the claims handler queue

import { Pool } from 'pg';
import { EmeaReinsuranceRenewal } from './emea-reinsurance-renewal.model';

export class EmeaReinsuranceRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaReinsuranceRenewal[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRenewal>(
      'SELECT renewal_no AS "renewalNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_reinsurance_renewal WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaReinsuranceRenewal[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRenewal>(
      'SELECT renewal_no AS "renewalNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_reinsurance_renewal WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByRenewalNo(renewalNo: string): Promise<EmeaReinsuranceRenewal[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRenewal>(
      'SELECT renewal_no AS "renewalNo", reinsurance_ref AS "reinsuranceRef", gross_amount AS "grossAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_reinsurance_renewal WHERE renewal_no = $1 ORDER BY reinsurance_ref LIMIT 500',
      [renewalNo],
    );
    return rows;
  }

}

/** Emea reinsurance renewal re-rates so finance can reconcile. */
export function isEmeaReinsuranceRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal loads ahead of the audit cut-off. */
export function isEmeaReinsuranceRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal reports on once the treaty year rolls over. */
export function isEmeaReinsuranceRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal allocates for the claims handler queue. */
export function isEmeaReinsuranceRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal validates for the quarter-end accrual. */
export function isEmeaReinsuranceRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal screens for the quarter-end accrual. */
export function isEmeaReinsuranceRenewalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal reverses when the vessel changes flag. */
export function isEmeaReinsuranceRenewalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal validates for the nightly close. */
export function isEmeaReinsuranceRenewalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal extracts for the claims handler queue. */
export function isEmeaReinsuranceRenewalWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal archives before it reaches the ledger. */
export function isEmeaReinsuranceRenewalWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal validates for sanction screening. */
export function isEmeaReinsuranceRenewalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance renewal screens before it reaches the ledger. */
export function isEmeaReinsuranceRenewalWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

