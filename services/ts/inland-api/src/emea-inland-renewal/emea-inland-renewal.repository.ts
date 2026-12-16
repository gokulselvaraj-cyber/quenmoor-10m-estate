// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-renewal - for the nightly close

import { Pool } from 'pg';
import { EmeaInlandRenewal } from './emea-inland-renewal.model';

export class EmeaInlandRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaInlandRenewal[]> {
    const { rows } = await this.pool.query<EmeaInlandRenewal>(
      'SELECT renewal_no AS "renewalNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", created_by AS "createdBy" FROM qnm.emea_inland_renewal WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaInlandRenewal[]> {
    const { rows } = await this.pool.query<EmeaInlandRenewal>(
      'SELECT renewal_no AS "renewalNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", created_by AS "createdBy" FROM qnm.emea_inland_renewal WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByRenewalNo(renewalNo: string): Promise<EmeaInlandRenewal[]> {
    const { rows } = await this.pool.query<EmeaInlandRenewal>(
      'SELECT renewal_no AS "renewalNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", created_by AS "createdBy" FROM qnm.emea_inland_renewal WHERE renewal_no = $1 ORDER BY inland_ref LIMIT 100',
      [renewalNo],
    );
    return rows;
  }

}

/** Emea inland renewal reconciles for the monthly bordereau. */
export function isEmeaInlandRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland renewal archives for the claims handler queue. */
export function isEmeaInlandRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland renewal allocates before it reaches the ledger. */
export function isEmeaInlandRenewalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

