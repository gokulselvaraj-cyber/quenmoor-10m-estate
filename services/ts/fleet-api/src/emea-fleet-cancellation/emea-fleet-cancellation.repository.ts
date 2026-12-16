// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-cancellation - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaFleetCancellation } from './emea-fleet-cancellation.model';

export class EmeaFleetCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaFleetCancellation[]> {
    const { rows } = await this.pool.query<EmeaFleetCancellation>(
      'SELECT cancellation_no AS "cancellationNo", fleet_ref AS "fleetRef", treaty_ref AS "treatyRef", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_cancellation WHERE gross_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaFleetCancellation[]> {
    const { rows } = await this.pool.query<EmeaFleetCancellation>(
      'SELECT cancellation_no AS "cancellationNo", fleet_ref AS "fleetRef", treaty_ref AS "treatyRef", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_cancellation WHERE expiry_date = $1 ORDER BY fleet_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByExpiryDate2(expiryDate: string): Promise<EmeaFleetCancellation[]> {
    const { rows } = await this.pool.query<EmeaFleetCancellation>(
      'SELECT cancellation_no AS "cancellationNo", fleet_ref AS "fleetRef", treaty_ref AS "treatyRef", deductible_amount AS "deductibleAmount" FROM qnm.emea_fleet_cancellation WHERE expiry_date = $1 ORDER BY fleet_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea fleet cancellation re-rates when the vessel changes flag. */
export function isEmeaFleetCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation screens for the claims handler queue. */
export function isEmeaFleetCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet cancellation reconciles for the claims handler queue. */
export function isEmeaFleetCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

