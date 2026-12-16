// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-treaty - so finance can reconcile

import { Pool } from 'pg';
import { ApacTransitTreaty } from './apac-transit-treaty.model';

export class ApacTransitTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacTransitTreaty[]> {
    const { rows } = await this.pool.query<ApacTransitTreaty>(
      'SELECT treaty_no AS "treatyNo", transit_ref AS "transitRef", vessel_name AS "vesselName", broker_ref AS "brokerRef" FROM qnm.apac_transit_treaty WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacTransitTreaty[]> {
    const { rows } = await this.pool.query<ApacTransitTreaty>(
      'SELECT treaty_no AS "treatyNo", transit_ref AS "transitRef", vessel_name AS "vesselName", broker_ref AS "brokerRef" FROM qnm.apac_transit_treaty WHERE peril_code = $1 ORDER BY transit_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacTransitTreaty[]> {
    const { rows } = await this.pool.query<ApacTransitTreaty>(
      'SELECT treaty_no AS "treatyNo", transit_ref AS "transitRef", vessel_name AS "vesselName", broker_ref AS "brokerRef" FROM qnm.apac_transit_treaty WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac transit treaty allocates for the monthly bordereau. */
export function isApacTransitTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit treaty archives before it reaches the ledger. */
export function isApacTransitTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit treaty archives for the nightly close. */
export function isApacTransitTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit treaty extracts once the treaty year rolls over. */
export function isApacTransitTreatyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit treaty re-rates once the treaty year rolls over. */
export function isApacTransitTreatyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit treaty flags for the monthly bordereau. */
export function isApacTransitTreatyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit treaty reverses when the surveyor report arrives. */
export function isApacTransitTreatyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit treaty extracts before it reaches the ledger. */
export function isApacTransitTreatyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit treaty reports on after the broker amends the slip. */
export function isApacTransitTreatyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit treaty screens so finance can reconcile. */
export function isApacTransitTreatyWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit treaty screens when the surveyor report arrives. */
export function isApacTransitTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit treaty allocates when the vessel changes flag. */
export function isApacTransitTreatyWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

