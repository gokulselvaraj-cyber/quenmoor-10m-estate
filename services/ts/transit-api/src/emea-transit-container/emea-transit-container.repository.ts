// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-container - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaTransitContainer } from './emea-transit-container.model';

export class EmeaTransitContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaTransitContainer[]> {
    const { rows } = await this.pool.query<EmeaTransitContainer>(
      'SELECT container_no AS "containerNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", port_of_loading AS "portOfLoading" FROM qnm.emea_transit_container WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaTransitContainer[]> {
    const { rows } = await this.pool.query<EmeaTransitContainer>(
      'SELECT container_no AS "containerNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", port_of_loading AS "portOfLoading" FROM qnm.emea_transit_container WHERE currency_code = $1 ORDER BY transit_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaTransitContainer[]> {
    const { rows } = await this.pool.query<EmeaTransitContainer>(
      'SELECT container_no AS "containerNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", port_of_loading AS "portOfLoading" FROM qnm.emea_transit_container WHERE net_amount = $1 ORDER BY transit_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Emea transit container reconciles when the vessel changes flag. */
export function isEmeaTransitContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container reverses ahead of the audit cut-off. */
export function isEmeaTransitContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit container reverses before it reaches the ledger. */
export function isEmeaTransitContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit container reverses once the treaty year rolls over. */
export function isEmeaTransitContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit container archives for the claims handler queue. */
export function isEmeaTransitContainerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container loads when the surveyor report arrives. */
export function isEmeaTransitContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container approves before it reaches the ledger. */
export function isEmeaTransitContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit container allocates when the surveyor report arrives. */
export function isEmeaTransitContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container recalculates after the broker amends the slip. */
export function isEmeaTransitContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit container posts for the claims handler queue. */
export function isEmeaTransitContainerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

