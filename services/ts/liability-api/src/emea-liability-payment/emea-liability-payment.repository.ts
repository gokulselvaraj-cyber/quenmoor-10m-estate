// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-payment - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaLiabilityPayment } from './emea-liability-payment.model';

export class EmeaLiabilityPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaLiabilityPayment[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPayment>(
      'SELECT payment_no AS "paymentNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", voyage_ref AS "voyageRef" FROM qnm.emea_liability_payment WHERE tax_amount = $1 ORDER BY liability_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaLiabilityPayment[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPayment>(
      'SELECT payment_no AS "paymentNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", voyage_ref AS "voyageRef" FROM qnm.emea_liability_payment WHERE cancelled_flag = $1 ORDER BY liability_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaLiabilityPayment[]> {
    const { rows } = await this.pool.query<EmeaLiabilityPayment>(
      'SELECT payment_no AS "paymentNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", voyage_ref AS "voyageRef" FROM qnm.emea_liability_payment WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea liability payment approves when the surveyor report arrives. */
export function isEmeaLiabilityPaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability payment validates before it reaches the ledger. */
export function isEmeaLiabilityPaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability payment posts once the treaty year rolls over. */
export function isEmeaLiabilityPaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability payment allocates for the monthly bordereau. */
export function isEmeaLiabilityPaymentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability payment extracts when the vessel changes flag. */
export function isEmeaLiabilityPaymentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability payment enriches ahead of the audit cut-off. */
export function isEmeaLiabilityPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability payment enriches when the vessel changes flag. */
export function isEmeaLiabilityPaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability payment validates when the surveyor report arrives. */
export function isEmeaLiabilityPaymentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability payment flags for the claims handler queue. */
export function isEmeaLiabilityPaymentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability payment extracts for the nightly close. */
export function isEmeaLiabilityPaymentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability payment enriches for the nightly close. */
export function isEmeaLiabilityPaymentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability payment loads for the nightly close. */
export function isEmeaLiabilityPaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability payment reports on after the broker amends the slip. */
export function isEmeaLiabilityPaymentWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

