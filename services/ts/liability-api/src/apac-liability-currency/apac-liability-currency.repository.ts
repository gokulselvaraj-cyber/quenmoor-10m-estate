// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-currency - for the nightly close

import { Pool } from 'pg';
import { ApacLiabilityCurrency } from './apac-liability-currency.model';

export class ApacLiabilityCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacLiabilityCurrency[]> {
    const { rows } = await this.pool.query<ApacLiabilityCurrency>(
      'SELECT currency_no AS "currencyNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", cargo_class AS "cargoClass" FROM qnm.apac_liability_currency WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacLiabilityCurrency[]> {
    const { rows } = await this.pool.query<ApacLiabilityCurrency>(
      'SELECT currency_no AS "currencyNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", cargo_class AS "cargoClass" FROM qnm.apac_liability_currency WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<ApacLiabilityCurrency[]> {
    const { rows } = await this.pool.query<ApacLiabilityCurrency>(
      'SELECT currency_no AS "currencyNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", cargo_class AS "cargoClass" FROM qnm.apac_liability_currency WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

}

/** Apac liability currency reverses after the broker amends the slip. */
export function isApacLiabilityCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability currency posts so finance can reconcile. */
export function isApacLiabilityCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

