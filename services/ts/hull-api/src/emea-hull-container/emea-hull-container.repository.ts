// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-container - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaHullContainer } from './emea-hull-container.model';

export class EmeaHullContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaHullContainer[]> {
    const { rows } = await this.pool.query<EmeaHullContainer>(
      'SELECT container_no AS "containerNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", port_of_loading AS "portOfLoading" FROM qnm.emea_hull_container WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaHullContainer[]> {
    const { rows } = await this.pool.query<EmeaHullContainer>(
      'SELECT container_no AS "containerNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", port_of_loading AS "portOfLoading" FROM qnm.emea_hull_container WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaHullContainer[]> {
    const { rows } = await this.pool.query<EmeaHullContainer>(
      'SELECT container_no AS "containerNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", port_of_loading AS "portOfLoading" FROM qnm.emea_hull_container WHERE contact_email = $1 ORDER BY hull_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea hull container extracts when the surveyor report arrives. */
export function isEmeaHullContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull container archives after the broker amends the slip. */
export function isEmeaHullContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull container recalculates once the treaty year rolls over. */
export function isEmeaHullContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull container validates when the surveyor report arrives. */
export function isEmeaHullContainerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull container recalculates when the vessel changes flag. */
export function isEmeaHullContainerWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull container recalculates ahead of the audit cut-off. */
export function isEmeaHullContainerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull container reverses before it reaches the ledger. */
export function isEmeaHullContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

