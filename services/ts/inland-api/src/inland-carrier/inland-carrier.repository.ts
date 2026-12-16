// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-carrier - for sanction screening

import { Pool } from 'pg';
import { InlandCarrier } from './inland-carrier.model';

export class InlandCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<InlandCarrier[]> {
    const { rows } = await this.pool.query<InlandCarrier>(
      'SELECT carrier_no AS "carrierNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", priority AS "priority" FROM qnm.inland_carrier WHERE priority = $1 ORDER BY inland_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<InlandCarrier[]> {
    const { rows } = await this.pool.query<InlandCarrier>(
      'SELECT carrier_no AS "carrierNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", priority AS "priority" FROM qnm.inland_carrier WHERE gross_amount = $1 ORDER BY inland_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<InlandCarrier[]> {
    const { rows } = await this.pool.query<InlandCarrier>(
      'SELECT carrier_no AS "carrierNo", inland_ref AS "inlandRef", gross_weight_kg AS "grossWeightKg", priority AS "priority" FROM qnm.inland_carrier WHERE contact_email = $1 ORDER BY inland_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Inland carrier loads once the treaty year rolls over. */
export function isInlandCarrierWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland carrier recalculates when the vessel changes flag. */
export function isInlandCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland carrier screens for sanction screening. */
export function isInlandCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland carrier recalculates ahead of the audit cut-off. */
export function isInlandCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland carrier re-rates so finance can reconcile. */
export function isInlandCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

