// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-carrier - ahead of the audit cut-off

import { Pool } from 'pg';
import { MarineCarrier } from './marine-carrier.model';

export class MarineCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<MarineCarrier[]> {
    const { rows } = await this.pool.query<MarineCarrier>(
      'SELECT carrier_no AS "carrierNo", marine_ref AS "marineRef", currency_code AS "currencyCode", priority AS "priority" FROM qnm.marine_carrier WHERE port_of_loading = $1 ORDER BY marine_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<MarineCarrier[]> {
    const { rows } = await this.pool.query<MarineCarrier>(
      'SELECT carrier_no AS "carrierNo", marine_ref AS "marineRef", currency_code AS "currencyCode", priority AS "priority" FROM qnm.marine_carrier WHERE currency_code = $1 ORDER BY marine_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<MarineCarrier[]> {
    const { rows } = await this.pool.query<MarineCarrier>(
      'SELECT carrier_no AS "carrierNo", marine_ref AS "marineRef", currency_code AS "currencyCode", priority AS "priority" FROM qnm.marine_carrier WHERE gross_weight_kg = $1 ORDER BY marine_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Marine carrier validates for the monthly bordereau. */
export function isMarineCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine carrier allocates before it reaches the ledger. */
export function isMarineCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine carrier enriches before it reaches the ledger. */
export function isMarineCarrierWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine carrier posts so finance can reconcile. */
export function isMarineCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine carrier recalculates for the quarter-end accrual. */
export function isMarineCarrierWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine carrier flags before it reaches the ledger. */
export function isMarineCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine carrier extracts after the broker amends the slip. */
export function isMarineCarrierWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine carrier allocates for the claims handler queue. */
export function isMarineCarrierWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine carrier screens ahead of the audit cut-off. */
export function isMarineCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

