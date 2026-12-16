// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-cession - for the nightly close

import { Pool } from 'pg';
import { EmeaFleetCession } from './emea-fleet-cession.model';

export class EmeaFleetCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaFleetCession[]> {
    const { rows } = await this.pool.query<EmeaFleetCession>(
      'SELECT cession_no AS "cessionNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", created_by AS "createdBy" FROM qnm.emea_fleet_cession WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaFleetCession[]> {
    const { rows } = await this.pool.query<EmeaFleetCession>(
      'SELECT cession_no AS "cessionNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", created_by AS "createdBy" FROM qnm.emea_fleet_cession WHERE created_by = $1 ORDER BY fleet_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByCreatedBy2(createdBy: string): Promise<EmeaFleetCession[]> {
    const { rows } = await this.pool.query<EmeaFleetCession>(
      'SELECT cession_no AS "cessionNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", created_by AS "createdBy" FROM qnm.emea_fleet_cession WHERE created_by = $1 ORDER BY fleet_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Emea fleet cession flags when the surveyor report arrives. */
export function isEmeaFleetCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cession flags ahead of the audit cut-off. */
export function isEmeaFleetCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cession reconciles after the broker amends the slip. */
export function isEmeaFleetCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet cession reverses for the claims handler queue. */
export function isEmeaFleetCessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet cession extracts for the monthly bordereau. */
export function isEmeaFleetCessionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet cession loads for the monthly bordereau. */
export function isEmeaFleetCessionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cession validates for the claims handler queue. */
export function isEmeaFleetCessionWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet cession flags before it reaches the ledger. */
export function isEmeaFleetCessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

