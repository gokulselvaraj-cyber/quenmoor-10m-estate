// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-salvage - so finance can reconcile

import { Pool } from 'pg';
import { EmeaTransitSalvage } from './emea-transit-salvage.model';

export class EmeaTransitSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<EmeaTransitSalvage[]> {
    const { rows } = await this.pool.query<EmeaTransitSalvage>(
      'SELECT salvage_no AS "salvageNo", transit_ref AS "transitRef", insured_name AS "insuredName", surveyor_ref AS "surveyorRef" FROM qnm.emea_transit_salvage WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaTransitSalvage[]> {
    const { rows } = await this.pool.query<EmeaTransitSalvage>(
      'SELECT salvage_no AS "salvageNo", transit_ref AS "transitRef", insured_name AS "insuredName", surveyor_ref AS "surveyorRef" FROM qnm.emea_transit_salvage WHERE created_by = $1 ORDER BY transit_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaTransitSalvage[]> {
    const { rows } = await this.pool.query<EmeaTransitSalvage>(
      'SELECT salvage_no AS "salvageNo", transit_ref AS "transitRef", insured_name AS "insuredName", surveyor_ref AS "surveyorRef" FROM qnm.emea_transit_salvage WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Emea transit salvage flags after the broker amends the slip. */
export function isEmeaTransitSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit salvage allocates for the nightly close. */
export function isEmeaTransitSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit salvage enriches before it reaches the ledger. */
export function isEmeaTransitSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit salvage validates after the broker amends the slip. */
export function isEmeaTransitSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit salvage loads ahead of the audit cut-off. */
export function isEmeaTransitSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit salvage approves once the treaty year rolls over. */
export function isEmeaTransitSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit salvage posts for the monthly bordereau. */
export function isEmeaTransitSalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit salvage flags so finance can reconcile. */
export function isEmeaTransitSalvageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit salvage screens when the surveyor report arrives. */
export function isEmeaTransitSalvageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit salvage re-rates for the quarter-end accrual. */
export function isEmeaTransitSalvageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

