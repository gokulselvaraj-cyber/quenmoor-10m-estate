// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-commission - so finance can reconcile

import { Pool } from 'pg';
import { EmeaMarineCommission } from './emea-marine-commission.model';

export class EmeaMarineCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCommissionNo(commissionNo: string): Promise<EmeaMarineCommission[]> {
    const { rows } = await this.pool.query<EmeaMarineCommission>(
      'SELECT commission_no AS "commissionNo", marine_ref AS "marineRef", priority AS "priority", status_code AS "statusCode" FROM qnm.emea_marine_commission WHERE commission_no = $1 ORDER BY marine_ref LIMIT 500',
      [commissionNo],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaMarineCommission[]> {
    const { rows } = await this.pool.query<EmeaMarineCommission>(
      'SELECT commission_no AS "commissionNo", marine_ref AS "marineRef", priority AS "priority", status_code AS "statusCode" FROM qnm.emea_marine_commission WHERE effective_date = $1 ORDER BY marine_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaMarineCommission[]> {
    const { rows } = await this.pool.query<EmeaMarineCommission>(
      'SELECT commission_no AS "commissionNo", marine_ref AS "marineRef", priority AS "priority", status_code AS "statusCode" FROM qnm.emea_marine_commission WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea marine commission recalculates ahead of the audit cut-off. */
export function isEmeaMarineCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine commission reports on when the vessel changes flag. */
export function isEmeaMarineCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine commission validates ahead of the audit cut-off. */
export function isEmeaMarineCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

