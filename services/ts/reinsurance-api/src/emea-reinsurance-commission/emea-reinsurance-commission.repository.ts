// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-commission - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaReinsuranceCommission } from './emea-reinsurance-commission.model';

export class EmeaReinsuranceCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaReinsuranceCommission[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCommission>(
      'SELECT commission_no AS "commissionNo", reinsurance_ref AS "reinsuranceRef", tax_amount AS "taxAmount", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_commission WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaReinsuranceCommission[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCommission>(
      'SELECT commission_no AS "commissionNo", reinsurance_ref AS "reinsuranceRef", tax_amount AS "taxAmount", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_commission WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaReinsuranceCommission[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceCommission>(
      'SELECT commission_no AS "commissionNo", reinsurance_ref AS "reinsuranceRef", tax_amount AS "taxAmount", lien_flag AS "lienFlag" FROM qnm.emea_reinsurance_commission WHERE port_of_discharge = $1 ORDER BY reinsurance_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea reinsurance commission reconciles ahead of the audit cut-off. */
export function isEmeaReinsuranceCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission archives when the surveyor report arrives. */
export function isEmeaReinsuranceCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission loads when the vessel changes flag. */
export function isEmeaReinsuranceCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

