// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-renewal - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaTransitRenewal } from './emea-transit-renewal.model';

export class EmeaTransitRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<EmeaTransitRenewal[]> {
    const { rows } = await this.pool.query<EmeaTransitRenewal>(
      'SELECT renewal_no AS "renewalNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", treaty_ref AS "treatyRef" FROM qnm.emea_transit_renewal WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaTransitRenewal[]> {
    const { rows } = await this.pool.query<EmeaTransitRenewal>(
      'SELECT renewal_no AS "renewalNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", treaty_ref AS "treatyRef" FROM qnm.emea_transit_renewal WHERE quantity = $1 ORDER BY transit_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByVoyageRef2(voyageRef: string): Promise<EmeaTransitRenewal[]> {
    const { rows } = await this.pool.query<EmeaTransitRenewal>(
      'SELECT renewal_no AS "renewalNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", treaty_ref AS "treatyRef" FROM qnm.emea_transit_renewal WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea transit renewal reports on when the surveyor report arrives. */
export function isEmeaTransitRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit renewal enriches ahead of the audit cut-off. */
export function isEmeaTransitRenewalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit renewal posts for the claims handler queue. */
export function isEmeaTransitRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit renewal recalculates for the claims handler queue. */
export function isEmeaTransitRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit renewal approves for the nightly close. */
export function isEmeaTransitRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit renewal reverses after the broker amends the slip. */
export function isEmeaTransitRenewalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit renewal screens for the claims handler queue. */
export function isEmeaTransitRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit renewal archives when the surveyor report arrives. */
export function isEmeaTransitRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

