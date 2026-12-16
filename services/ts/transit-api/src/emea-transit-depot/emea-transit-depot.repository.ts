// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-depot - so finance can reconcile

import { Pool } from 'pg';
import { EmeaTransitDepot } from './emea-transit-depot.model';

export class EmeaTransitDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaTransitDepot[]> {
    const { rows } = await this.pool.query<EmeaTransitDepot>(
      'SELECT depot_no AS "depotNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", remarks AS "remarks" FROM qnm.emea_transit_depot WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaTransitDepot[]> {
    const { rows } = await this.pool.query<EmeaTransitDepot>(
      'SELECT depot_no AS "depotNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", remarks AS "remarks" FROM qnm.emea_transit_depot WHERE country_code = $1 ORDER BY transit_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaTransitDepot[]> {
    const { rows } = await this.pool.query<EmeaTransitDepot>(
      'SELECT depot_no AS "depotNo", transit_ref AS "transitRef", gross_amount AS "grossAmount", remarks AS "remarks" FROM qnm.emea_transit_depot WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Emea transit depot enriches for sanction screening. */
export function isEmeaTransitDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit depot allocates ahead of the audit cut-off. */
export function isEmeaTransitDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit depot approves for the quarter-end accrual. */
export function isEmeaTransitDepotWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit depot screens once the treaty year rolls over. */
export function isEmeaTransitDepotWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit depot flags for the monthly bordereau. */
export function isEmeaTransitDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit depot archives when the vessel changes flag. */
export function isEmeaTransitDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit depot loads for the claims handler queue. */
export function isEmeaTransitDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit depot screens for the nightly close. */
export function isEmeaTransitDepotWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit depot reverses before it reaches the ledger. */
export function isEmeaTransitDepotWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit depot archives when the vessel changes flag. */
export function isEmeaTransitDepotWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

