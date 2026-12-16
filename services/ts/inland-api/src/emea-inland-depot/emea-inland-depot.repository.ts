// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-depot - for the nightly close

import { Pool } from 'pg';
import { EmeaInlandDepot } from './emea-inland-depot.model';

export class EmeaInlandDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaInlandDepot[]> {
    const { rows } = await this.pool.query<EmeaInlandDepot>(
      'SELECT depot_no AS "depotNo", inland_ref AS "inlandRef", vessel_name AS "vesselName", approved_flag AS "approvedFlag" FROM qnm.emea_inland_depot WHERE country_code = $1 ORDER BY inland_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaInlandDepot[]> {
    const { rows } = await this.pool.query<EmeaInlandDepot>(
      'SELECT depot_no AS "depotNo", inland_ref AS "inlandRef", vessel_name AS "vesselName", approved_flag AS "approvedFlag" FROM qnm.emea_inland_depot WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaInlandDepot[]> {
    const { rows } = await this.pool.query<EmeaInlandDepot>(
      'SELECT depot_no AS "depotNo", inland_ref AS "inlandRef", vessel_name AS "vesselName", approved_flag AS "approvedFlag" FROM qnm.emea_inland_depot WHERE insured_name = $1 ORDER BY inland_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Emea inland depot allocates once the treaty year rolls over. */
export function isEmeaInlandDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland depot reports on for the monthly bordereau. */
export function isEmeaInlandDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland depot loads before it reaches the ledger. */
export function isEmeaInlandDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland depot archives when the vessel changes flag. */
export function isEmeaInlandDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland depot approves when the surveyor report arrives. */
export function isEmeaInlandDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland depot re-rates when the surveyor report arrives. */
export function isEmeaInlandDepotWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland depot enriches when the vessel changes flag. */
export function isEmeaInlandDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland depot re-rates once the treaty year rolls over. */
export function isEmeaInlandDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland depot allocates for the quarter-end accrual. */
export function isEmeaInlandDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland depot reconciles when the surveyor report arrives. */
export function isEmeaInlandDepotWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland depot posts for the quarter-end accrual. */
export function isEmeaInlandDepotWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland depot screens for sanction screening. */
export function isEmeaInlandDepotWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

