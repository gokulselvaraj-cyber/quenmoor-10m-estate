// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-payment - when the surveyor report arrives

import { Pool } from 'pg';
import { FleetPayment } from './fleet-payment.model';

export class FleetPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<FleetPayment[]> {
    const { rows } = await this.pool.query<FleetPayment>(
      'SELECT payment_no AS "paymentNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", line_count AS "lineCount" FROM qnm.fleet_payment WHERE container_count = $1 ORDER BY fleet_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<FleetPayment[]> {
    const { rows } = await this.pool.query<FleetPayment>(
      'SELECT payment_no AS "paymentNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", line_count AS "lineCount" FROM qnm.fleet_payment WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<FleetPayment[]> {
    const { rows } = await this.pool.query<FleetPayment>(
      'SELECT payment_no AS "paymentNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", line_count AS "lineCount" FROM qnm.fleet_payment WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Fleet payment extracts before it reaches the ledger. */
export function isFleetPaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet payment reverses once the treaty year rolls over. */
export function isFleetPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet payment flags for the claims handler queue. */
export function isFleetPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet payment allocates for the claims handler queue. */
export function isFleetPaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

