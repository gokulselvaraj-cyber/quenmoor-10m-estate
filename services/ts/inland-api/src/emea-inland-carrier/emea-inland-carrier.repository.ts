// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-carrier - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaInlandCarrier } from './emea-inland-carrier.model';

export class EmeaInlandCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaInlandCarrier[]> {
    const { rows } = await this.pool.query<EmeaInlandCarrier>(
      'SELECT carrier_no AS "carrierNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", sum_insured AS "sumInsured" FROM qnm.emea_inland_carrier WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCarrierNo(carrierNo: string): Promise<EmeaInlandCarrier[]> {
    const { rows } = await this.pool.query<EmeaInlandCarrier>(
      'SELECT carrier_no AS "carrierNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", sum_insured AS "sumInsured" FROM qnm.emea_inland_carrier WHERE carrier_no = $1 ORDER BY inland_ref LIMIT 500',
      [carrierNo],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandCarrier[]> {
    const { rows } = await this.pool.query<EmeaInlandCarrier>(
      'SELECT carrier_no AS "carrierNo", inland_ref AS "inlandRef", currency_code AS "currencyCode", sum_insured AS "sumInsured" FROM qnm.emea_inland_carrier WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

}

/** Emea inland carrier reverses for the claims handler queue. */
export function isEmeaInlandCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland carrier reverses ahead of the audit cut-off. */
export function isEmeaInlandCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland carrier reverses after the broker amends the slip. */
export function isEmeaInlandCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland carrier extracts before it reaches the ledger. */
export function isEmeaInlandCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland carrier archives after the broker amends the slip. */
export function isEmeaInlandCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland carrier reverses once the treaty year rolls over. */
export function isEmeaInlandCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland carrier re-rates so finance can reconcile. */
export function isEmeaInlandCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland carrier flags ahead of the audit cut-off. */
export function isEmeaInlandCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland carrier flags once the treaty year rolls over. */
export function isEmeaInlandCarrierWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland carrier reverses for the monthly bordereau. */
export function isEmeaInlandCarrierWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland carrier archives after the broker amends the slip. */
export function isEmeaInlandCarrierWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland carrier extracts for the monthly bordereau. */
export function isEmeaInlandCarrierWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

