// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-carrier - for sanction screening

import { Pool } from 'pg';
import { EmeaHullCarrier } from './emea-hull-carrier.model';

export class EmeaHullCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaHullCarrier[]> {
    const { rows } = await this.pool.query<EmeaHullCarrier>(
      'SELECT carrier_no AS "carrierNo", hull_ref AS "hullRef", contact_email AS "contactEmail", status_code AS "statusCode" FROM qnm.emea_hull_carrier WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<EmeaHullCarrier[]> {
    const { rows } = await this.pool.query<EmeaHullCarrier>(
      'SELECT carrier_no AS "carrierNo", hull_ref AS "hullRef", contact_email AS "contactEmail", status_code AS "statusCode" FROM qnm.emea_hull_carrier WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaHullCarrier[]> {
    const { rows } = await this.pool.query<EmeaHullCarrier>(
      'SELECT carrier_no AS "carrierNo", hull_ref AS "hullRef", contact_email AS "contactEmail", status_code AS "statusCode" FROM qnm.emea_hull_carrier WHERE remarks = $1 ORDER BY hull_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Emea hull carrier archives after the broker amends the slip. */
export function isEmeaHullCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull carrier validates so finance can reconcile. */
export function isEmeaHullCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull carrier approves when the surveyor report arrives. */
export function isEmeaHullCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull carrier extracts for sanction screening. */
export function isEmeaHullCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull carrier approves for the claims handler queue. */
export function isEmeaHullCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

