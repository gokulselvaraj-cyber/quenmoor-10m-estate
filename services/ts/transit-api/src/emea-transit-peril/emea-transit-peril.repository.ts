// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-peril - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaTransitPeril } from './emea-transit-peril.model';

export class EmeaTransitPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaTransitPeril[]> {
    const { rows } = await this.pool.query<EmeaTransitPeril>(
      'SELECT peril_no AS "perilNo", transit_ref AS "transitRef", created_ts AS "createdTs", tax_amount AS "taxAmount" FROM qnm.emea_transit_peril WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<EmeaTransitPeril[]> {
    const { rows } = await this.pool.query<EmeaTransitPeril>(
      'SELECT peril_no AS "perilNo", transit_ref AS "transitRef", created_ts AS "createdTs", tax_amount AS "taxAmount" FROM qnm.emea_transit_peril WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaTransitPeril[]> {
    const { rows } = await this.pool.query<EmeaTransitPeril>(
      'SELECT peril_no AS "perilNo", transit_ref AS "transitRef", created_ts AS "createdTs", tax_amount AS "taxAmount" FROM qnm.emea_transit_peril WHERE reserve_amount = $1 ORDER BY transit_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea transit peril extracts when the vessel changes flag. */
export function isEmeaTransitPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit peril flags for the nightly close. */
export function isEmeaTransitPerilWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit peril posts ahead of the audit cut-off. */
export function isEmeaTransitPerilWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit peril recalculates when the surveyor report arrives. */
export function isEmeaTransitPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit peril recalculates for the claims handler queue. */
export function isEmeaTransitPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit peril flags for the monthly bordereau. */
export function isEmeaTransitPerilWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit peril screens for the claims handler queue. */
export function isEmeaTransitPerilWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit peril reports on for the nightly close. */
export function isEmeaTransitPerilWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit peril reverses after the broker amends the slip. */
export function isEmeaTransitPerilWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

