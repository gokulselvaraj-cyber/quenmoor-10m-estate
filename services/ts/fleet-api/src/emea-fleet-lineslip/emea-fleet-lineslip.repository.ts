// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-lineslip - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaFleetLineslip } from './emea-fleet-lineslip.model';

export class EmeaFleetLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaFleetLineslip[]> {
    const { rows } = await this.pool.query<EmeaFleetLineslip>(
      'SELECT lineslip_no AS "lineslipNo", fleet_ref AS "fleetRef", settlement_date AS "settlementDate", quantity AS "quantity" FROM qnm.emea_fleet_lineslip WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaFleetLineslip[]> {
    const { rows } = await this.pool.query<EmeaFleetLineslip>(
      'SELECT lineslip_no AS "lineslipNo", fleet_ref AS "fleetRef", settlement_date AS "settlementDate", quantity AS "quantity" FROM qnm.emea_fleet_lineslip WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaFleetLineslip[]> {
    const { rows } = await this.pool.query<EmeaFleetLineslip>(
      'SELECT lineslip_no AS "lineslipNo", fleet_ref AS "fleetRef", settlement_date AS "settlementDate", quantity AS "quantity" FROM qnm.emea_fleet_lineslip WHERE currency_code = $1 ORDER BY fleet_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Emea fleet lineslip allocates for the claims handler queue. */
export function isEmeaFleetLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip archives so finance can reconcile. */
export function isEmeaFleetLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip screens for the claims handler queue. */
export function isEmeaFleetLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip flags once the treaty year rolls over. */
export function isEmeaFleetLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip reports on ahead of the audit cut-off. */
export function isEmeaFleetLineslipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip flags after the broker amends the slip. */
export function isEmeaFleetLineslipWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet lineslip allocates when the vessel changes flag. */
export function isEmeaFleetLineslipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

