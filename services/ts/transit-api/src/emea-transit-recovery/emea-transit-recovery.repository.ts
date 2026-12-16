// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-recovery - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaTransitRecovery } from './emea-transit-recovery.model';

export class EmeaTransitRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaTransitRecovery[]> {
    const { rows } = await this.pool.query<EmeaTransitRecovery>(
      'SELECT recovery_no AS "recoveryNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", line_count AS "lineCount" FROM qnm.emea_transit_recovery WHERE country_code = $1 ORDER BY transit_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaTransitRecovery[]> {
    const { rows } = await this.pool.query<EmeaTransitRecovery>(
      'SELECT recovery_no AS "recoveryNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", line_count AS "lineCount" FROM qnm.emea_transit_recovery WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaTransitRecovery[]> {
    const { rows } = await this.pool.query<EmeaTransitRecovery>(
      'SELECT recovery_no AS "recoveryNo", transit_ref AS "transitRef", port_of_loading AS "portOfLoading", line_count AS "lineCount" FROM qnm.emea_transit_recovery WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea transit recovery archives when the surveyor report arrives. */
export function isEmeaTransitRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit recovery reconciles once the treaty year rolls over. */
export function isEmeaTransitRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit recovery extracts for the quarter-end accrual. */
export function isEmeaTransitRecoveryWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit recovery flags when the vessel changes flag. */
export function isEmeaTransitRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit recovery reverses for the quarter-end accrual. */
export function isEmeaTransitRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

