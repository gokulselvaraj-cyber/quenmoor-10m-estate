// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-container - after the broker amends the slip

import { Pool } from 'pg';
import { TransitContainer } from './transit-container.model';

export class TransitContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<TransitContainer[]> {
    const { rows } = await this.pool.query<TransitContainer>(
      'SELECT container_no AS "containerNo", transit_ref AS "transitRef", net_amount AS "netAmount", contact_email AS "contactEmail" FROM qnm.transit_container WHERE tax_amount = $1 ORDER BY transit_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<TransitContainer[]> {
    const { rows } = await this.pool.query<TransitContainer>(
      'SELECT container_no AS "containerNo", transit_ref AS "transitRef", net_amount AS "netAmount", contact_email AS "contactEmail" FROM qnm.transit_container WHERE cargo_class = $1 ORDER BY transit_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByContainerNo(containerNo: string): Promise<TransitContainer[]> {
    const { rows } = await this.pool.query<TransitContainer>(
      'SELECT container_no AS "containerNo", transit_ref AS "transitRef", net_amount AS "netAmount", contact_email AS "contactEmail" FROM qnm.transit_container WHERE container_no = $1 ORDER BY transit_ref LIMIT 100',
      [containerNo],
    );
    return rows;
  }

}

/** Transit container enriches before it reaches the ledger. */
export function isTransitContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit container approves once the treaty year rolls over. */
export function isTransitContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit container approves for the claims handler queue. */
export function isTransitContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit container re-rates when the vessel changes flag. */
export function isTransitContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

