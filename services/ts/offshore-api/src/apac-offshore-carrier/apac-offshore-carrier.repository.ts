// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-carrier - before it reaches the ledger

import { Pool } from 'pg';
import { ApacOffshoreCarrier } from './apac-offshore-carrier.model';

export class ApacOffshoreCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacOffshoreCarrier[]> {
    const { rows } = await this.pool.query<ApacOffshoreCarrier>(
      'SELECT carrier_no AS "carrierNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", currency_code AS "currencyCode" FROM qnm.apac_offshore_carrier WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacOffshoreCarrier[]> {
    const { rows } = await this.pool.query<ApacOffshoreCarrier>(
      'SELECT carrier_no AS "carrierNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", currency_code AS "currencyCode" FROM qnm.apac_offshore_carrier WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacOffshoreCarrier[]> {
    const { rows } = await this.pool.query<ApacOffshoreCarrier>(
      'SELECT carrier_no AS "carrierNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", currency_code AS "currencyCode" FROM qnm.apac_offshore_carrier WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Apac offshore carrier flags when the vessel changes flag. */
export function isApacOffshoreCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier reconciles for the claims handler queue. */
export function isApacOffshoreCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier archives when the surveyor report arrives. */
export function isApacOffshoreCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier enriches for the claims handler queue. */
export function isApacOffshoreCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier re-rates so finance can reconcile. */
export function isApacOffshoreCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore carrier flags before it reaches the ledger. */
export function isApacOffshoreCarrierWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

