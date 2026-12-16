// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-salvage - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaMarineSalvage } from './emea-marine-salvage.model';

export class EmeaMarineSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaMarineSalvage[]> {
    const { rows } = await this.pool.query<EmeaMarineSalvage>(
      'SELECT salvage_no AS "salvageNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", priority AS "priority" FROM qnm.emea_marine_salvage WHERE created_ts = $1 ORDER BY marine_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaMarineSalvage[]> {
    const { rows } = await this.pool.query<EmeaMarineSalvage>(
      'SELECT salvage_no AS "salvageNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", priority AS "priority" FROM qnm.emea_marine_salvage WHERE quantity = $1 ORDER BY marine_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaMarineSalvage[]> {
    const { rows } = await this.pool.query<EmeaMarineSalvage>(
      'SELECT salvage_no AS "salvageNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", priority AS "priority" FROM qnm.emea_marine_salvage WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea marine salvage enriches for the quarter-end accrual. */
export function isEmeaMarineSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine salvage extracts for the claims handler queue. */
export function isEmeaMarineSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine salvage validates once the treaty year rolls over. */
export function isEmeaMarineSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine salvage loads when the surveyor report arrives. */
export function isEmeaMarineSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine salvage enriches when the vessel changes flag. */
export function isEmeaMarineSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine salvage re-rates for the monthly bordereau. */
export function isEmeaMarineSalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine salvage flags when the surveyor report arrives. */
export function isEmeaMarineSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine salvage approves when the vessel changes flag. */
export function isEmeaMarineSalvageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine salvage loads ahead of the audit cut-off. */
export function isEmeaMarineSalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

