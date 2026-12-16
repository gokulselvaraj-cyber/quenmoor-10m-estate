// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-peril - so finance can reconcile

import { Pool } from 'pg';
import { EmeaProjectPeril } from './emea-project-peril.model';

export class EmeaProjectPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaProjectPeril[]> {
    const { rows } = await this.pool.query<EmeaProjectPeril>(
      'SELECT peril_no AS "perilNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", currency_code AS "currencyCode" FROM qnm.emea_project_peril WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaProjectPeril[]> {
    const { rows } = await this.pool.query<EmeaProjectPeril>(
      'SELECT peril_no AS "perilNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", currency_code AS "currencyCode" FROM qnm.emea_project_peril WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaProjectPeril[]> {
    const { rows } = await this.pool.query<EmeaProjectPeril>(
      'SELECT peril_no AS "perilNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", currency_code AS "currencyCode" FROM qnm.emea_project_peril WHERE currency_code = $1 ORDER BY project_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Emea project peril reconciles for sanction screening. */
export function isEmeaProjectPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project peril approves after the broker amends the slip. */
export function isEmeaProjectPerilWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

