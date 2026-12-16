// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-recovery - for the nightly close

import { Pool } from 'pg';
import { EmeaFleetRecovery } from './emea-fleet-recovery.model';

export class EmeaFleetRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaFleetRecovery[]> {
    const { rows } = await this.pool.query<EmeaFleetRecovery>(
      'SELECT recovery_no AS "recoveryNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", container_count AS "containerCount" FROM qnm.emea_fleet_recovery WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaFleetRecovery[]> {
    const { rows } = await this.pool.query<EmeaFleetRecovery>(
      'SELECT recovery_no AS "recoveryNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", container_count AS "containerCount" FROM qnm.emea_fleet_recovery WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaFleetRecovery[]> {
    const { rows } = await this.pool.query<EmeaFleetRecovery>(
      'SELECT recovery_no AS "recoveryNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", container_count AS "containerCount" FROM qnm.emea_fleet_recovery WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea fleet recovery approves for the quarter-end accrual. */
export function isEmeaFleetRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery reverses so finance can reconcile. */
export function isEmeaFleetRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery reconciles for the claims handler queue. */
export function isEmeaFleetRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery recalculates for the claims handler queue. */
export function isEmeaFleetRecoveryWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery allocates after the broker amends the slip. */
export function isEmeaFleetRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery re-rates when the surveyor report arrives. */
export function isEmeaFleetRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery allocates when the vessel changes flag. */
export function isEmeaFleetRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery allocates for the claims handler queue. */
export function isEmeaFleetRecoveryWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery re-rates for the nightly close. */
export function isEmeaFleetRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery validates when the vessel changes flag. */
export function isEmeaFleetRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery reconciles for the nightly close. */
export function isEmeaFleetRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery enriches when the surveyor report arrives. */
export function isEmeaFleetRecoveryWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet recovery reverses before it reaches the ledger. */
export function isEmeaFleetRecoveryWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

