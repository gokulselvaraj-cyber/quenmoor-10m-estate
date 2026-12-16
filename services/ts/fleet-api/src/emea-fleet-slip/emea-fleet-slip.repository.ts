// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-slip - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaFleetSlip } from './emea-fleet-slip.model';

export class EmeaFleetSlipRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetSlip[]> {
    const { rows } = await this.pool.query<EmeaFleetSlip>(
      'SELECT slip_no AS "slipNo", fleet_ref AS "fleetRef", created_by AS "createdBy", country_code AS "countryCode" FROM qnm.emea_fleet_slip WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [fleetRef],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaFleetSlip[]> {
    const { rows } = await this.pool.query<EmeaFleetSlip>(
      'SELECT slip_no AS "slipNo", fleet_ref AS "fleetRef", created_by AS "createdBy", country_code AS "countryCode" FROM qnm.emea_fleet_slip WHERE status_code = $1 ORDER BY fleet_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaFleetSlip[]> {
    const { rows } = await this.pool.query<EmeaFleetSlip>(
      'SELECT slip_no AS "slipNo", fleet_ref AS "fleetRef", created_by AS "createdBy", country_code AS "countryCode" FROM qnm.emea_fleet_slip WHERE country_code = $1 ORDER BY fleet_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Emea fleet slip loads for the nightly close. */
export function isEmeaFleetSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip loads ahead of the audit cut-off. */
export function isEmeaFleetSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip reverses once the treaty year rolls over. */
export function isEmeaFleetSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip allocates for sanction screening. */
export function isEmeaFleetSlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip posts for the nightly close. */
export function isEmeaFleetSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip extracts so finance can reconcile. */
export function isEmeaFleetSlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet slip reconciles ahead of the audit cut-off. */
export function isEmeaFleetSlipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet slip reports on ahead of the audit cut-off. */
export function isEmeaFleetSlipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip validates after the broker amends the slip. */
export function isEmeaFleetSlipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet slip archives for the quarter-end accrual. */
export function isEmeaFleetSlipWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet slip re-rates so finance can reconcile. */
export function isEmeaFleetSlipWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

