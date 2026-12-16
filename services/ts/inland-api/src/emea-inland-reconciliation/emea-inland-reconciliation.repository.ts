// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-reconciliation - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaInlandReconciliation } from './emea-inland-reconciliation.model';

export class EmeaInlandReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaInlandReconciliation[]> {
    const { rows } = await this.pool.query<EmeaInlandReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", inland_ref AS "inlandRef", country_code AS "countryCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_inland_reconciliation WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaInlandReconciliation[]> {
    const { rows } = await this.pool.query<EmeaInlandReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", inland_ref AS "inlandRef", country_code AS "countryCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_inland_reconciliation WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaInlandReconciliation[]> {
    const { rows } = await this.pool.query<EmeaInlandReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", inland_ref AS "inlandRef", country_code AS "countryCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_inland_reconciliation WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Emea inland reconciliation allocates once the treaty year rolls over. */
export function isEmeaInlandReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland reconciliation posts when the vessel changes flag. */
export function isEmeaInlandReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland reconciliation recalculates when the surveyor report arrives. */
export function isEmeaInlandReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland reconciliation allocates once the treaty year rolls over. */
export function isEmeaInlandReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

