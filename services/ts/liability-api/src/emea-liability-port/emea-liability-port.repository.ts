// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-port - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaLiabilityPort } from './emea-liability-port.model';

export class EmeaLiabilityPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<EmeaLiabilityPort[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPort>(
      'SELECT port_no AS "portNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", contact_email AS "contactEmail" FROM qnm.emea_liability_port WHERE priority = $1 ORDER BY liability_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaLiabilityPort[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPort>(
      'SELECT port_no AS "portNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", contact_email AS "contactEmail" FROM qnm.emea_liability_port WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByDeductibleAmount2(deductibleAmount: number): Promise<EmeaLiabilityPort[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPort>(
      'SELECT port_no AS "portNo", liability_ref AS "liabilityRef", deductible_amount AS "deductibleAmount", contact_email AS "contactEmail" FROM qnm.emea_liability_port WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea liability port approves before it reaches the ledger. */
export function isEmeaLiabilityPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability port recalculates when the vessel changes flag. */
export function isEmeaLiabilityPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability port extracts after the broker amends the slip. */
export function isEmeaLiabilityPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

