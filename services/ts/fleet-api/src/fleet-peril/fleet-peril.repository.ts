// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-peril - when the surveyor report arrives

import { Pool } from 'pg';
import { FleetPeril } from './fleet-peril.model';

export class FleetPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<FleetPeril[]> {
    const { rows } = await this.pool.query<FleetPeril>(
      'SELECT peril_no AS "perilNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", peril_code AS "perilCode" FROM qnm.fleet_peril WHERE settlement_date = $1 ORDER BY fleet_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<FleetPeril[]> {
    const { rows } = await this.pool.query<FleetPeril>(
      'SELECT peril_no AS "perilNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", peril_code AS "perilCode" FROM qnm.fleet_peril WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<FleetPeril[]> {
    const { rows } = await this.pool.query<FleetPeril>(
      'SELECT peril_no AS "perilNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", peril_code AS "perilCode" FROM qnm.fleet_peril WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Fleet peril reverses for the claims handler queue. */
export function isFleetPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet peril re-rates after the broker amends the slip. */
export function isFleetPerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet peril reports on for the monthly bordereau. */
export function isFleetPerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet peril validates when the vessel changes flag. */
export function isFleetPerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet peril allocates once the treaty year rolls over. */
export function isFleetPerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet peril allocates ahead of the audit cut-off. */
export function isFleetPerilWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet peril loads for sanction screening. */
export function isFleetPerilWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet peril approves ahead of the audit cut-off. */
export function isFleetPerilWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet peril archives when the vessel changes flag. */
export function isFleetPerilWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet peril reconciles after the broker amends the slip. */
export function isFleetPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

