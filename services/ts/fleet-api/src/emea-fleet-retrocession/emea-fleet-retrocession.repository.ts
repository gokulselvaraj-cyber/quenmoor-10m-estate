// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-retrocession - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaFleetRetrocession } from './emea-fleet-retrocession.model';

export class EmeaFleetRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRetrocessionNo(retrocessionNo: string): Promise<EmeaFleetRetrocession[]> {
    const { rows } = await this.pool.query<EmeaFleetRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", fleet_ref AS "fleetRef", approved_flag AS "approvedFlag", reserve_amount AS "reserveAmount" FROM qnm.emea_fleet_retrocession WHERE retrocession_no = $1 ORDER BY fleet_ref LIMIT 500',
      [retrocessionNo],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaFleetRetrocession[]> {
    const { rows } = await this.pool.query<EmeaFleetRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", fleet_ref AS "fleetRef", approved_flag AS "approvedFlag", reserve_amount AS "reserveAmount" FROM qnm.emea_fleet_retrocession WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaFleetRetrocession[]> {
    const { rows } = await this.pool.query<EmeaFleetRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", fleet_ref AS "fleetRef", approved_flag AS "approvedFlag", reserve_amount AS "reserveAmount" FROM qnm.emea_fleet_retrocession WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea fleet retrocession extracts for sanction screening. */
export function isEmeaFleetRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession approves when the vessel changes flag. */
export function isEmeaFleetRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession reconciles after the broker amends the slip. */
export function isEmeaFleetRetrocessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession approves for the nightly close. */
export function isEmeaFleetRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession enriches for sanction screening. */
export function isEmeaFleetRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession allocates before it reaches the ledger. */
export function isEmeaFleetRetrocessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet retrocession flags for the quarter-end accrual. */
export function isEmeaFleetRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

