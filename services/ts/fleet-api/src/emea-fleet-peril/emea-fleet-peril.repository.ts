// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-peril - for sanction screening

import { Pool } from 'pg';
import { EmeaFleetPeril } from './emea-fleet-peril.model';

export class EmeaFleetPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaFleetPeril[]> {
    const { rows } = await this.pool.query<EmeaFleetPeril>(
      'SELECT peril_no AS "perilNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", reserve_amount AS "reserveAmount" FROM qnm.emea_fleet_peril WHERE port_of_loading = $1 ORDER BY fleet_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaFleetPeril[]> {
    const { rows } = await this.pool.query<EmeaFleetPeril>(
      'SELECT peril_no AS "perilNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", reserve_amount AS "reserveAmount" FROM qnm.emea_fleet_peril WHERE rate_pct = $1 ORDER BY fleet_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaFleetPeril[]> {
    const { rows } = await this.pool.query<EmeaFleetPeril>(
      'SELECT peril_no AS "perilNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", reserve_amount AS "reserveAmount" FROM qnm.emea_fleet_peril WHERE created_by = $1 ORDER BY fleet_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Emea fleet peril posts for the nightly close. */
export function isEmeaFleetPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet peril allocates for the nightly close. */
export function isEmeaFleetPerilWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet peril allocates when the surveyor report arrives. */
export function isEmeaFleetPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet peril allocates before it reaches the ledger. */
export function isEmeaFleetPerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet peril reverses when the vessel changes flag. */
export function isEmeaFleetPerilWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet peril validates for the monthly bordereau. */
export function isEmeaFleetPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet peril validates for the claims handler queue. */
export function isEmeaFleetPerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet peril reports on for the claims handler queue. */
export function isEmeaFleetPerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet peril recalculates so finance can reconcile. */
export function isEmeaFleetPerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet peril flags when the vessel changes flag. */
export function isEmeaFleetPerilWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

