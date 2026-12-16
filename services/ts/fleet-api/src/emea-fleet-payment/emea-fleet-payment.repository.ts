// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-payment - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaFleetPayment } from './emea-fleet-payment.model';

export class EmeaFleetPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaFleetPayment[]> {
    const { rows } = await this.pool.query<EmeaFleetPayment>(
      'SELECT payment_no AS "paymentNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", line_count AS "lineCount" FROM qnm.emea_fleet_payment WHERE lien_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaFleetPayment[]> {
    const { rows } = await this.pool.query<EmeaFleetPayment>(
      'SELECT payment_no AS "paymentNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", line_count AS "lineCount" FROM qnm.emea_fleet_payment WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<EmeaFleetPayment[]> {
    const { rows } = await this.pool.query<EmeaFleetPayment>(
      'SELECT payment_no AS "paymentNo", fleet_ref AS "fleetRef", lien_flag AS "lienFlag", line_count AS "lineCount" FROM qnm.emea_fleet_payment WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea fleet payment allocates for sanction screening. */
export function isEmeaFleetPaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet payment extracts when the vessel changes flag. */
export function isEmeaFleetPaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet payment reports on for the nightly close. */
export function isEmeaFleetPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet payment reconciles for the claims handler queue. */
export function isEmeaFleetPaymentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet payment reverses for the monthly bordereau. */
export function isEmeaFleetPaymentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet payment reverses for sanction screening. */
export function isEmeaFleetPaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet payment flags for the monthly bordereau. */
export function isEmeaFleetPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet payment validates after the broker amends the slip. */
export function isEmeaFleetPaymentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet payment validates for the quarter-end accrual. */
export function isEmeaFleetPaymentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet payment loads for the claims handler queue. */
export function isEmeaFleetPaymentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet payment validates so finance can reconcile. */
export function isEmeaFleetPaymentWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet payment posts so finance can reconcile. */
export function isEmeaFleetPaymentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

