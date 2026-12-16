// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-port - for the nightly close

import { Pool } from 'pg';
import { ApacHullPort } from './apac-hull-port.model';

export class ApacHullPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacHullPort[]> {
    const { rows } = await this.pool.query<ApacHullPort>(
      'SELECT port_no AS "portNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", broker_ref AS "brokerRef" FROM qnm.apac_hull_port WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacHullPort[]> {
    const { rows } = await this.pool.query<ApacHullPort>(
      'SELECT port_no AS "portNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", broker_ref AS "brokerRef" FROM qnm.apac_hull_port WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacHullPort[]> {
    const { rows } = await this.pool.query<ApacHullPort>(
      'SELECT port_no AS "portNo", hull_ref AS "hullRef", gross_weight_kg AS "grossWeightKg", broker_ref AS "brokerRef" FROM qnm.apac_hull_port WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Apac hull port reports on once the treaty year rolls over. */
export function isApacHullPortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull port validates when the vessel changes flag. */
export function isApacHullPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull port loads so finance can reconcile. */
export function isApacHullPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull port approves for the nightly close. */
export function isApacHullPortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

