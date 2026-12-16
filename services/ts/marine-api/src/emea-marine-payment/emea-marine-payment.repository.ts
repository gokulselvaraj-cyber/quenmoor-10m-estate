// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-payment - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaMarinePayment } from './emea-marine-payment.model';

export class EmeaMarinePaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaMarinePayment[]> {
    const { rows } = await this.pool.query<EmeaMarinePayment>(
      'SELECT payment_no AS "paymentNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.emea_marine_payment WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaMarinePayment[]> {
    const { rows } = await this.pool.query<EmeaMarinePayment>(
      'SELECT payment_no AS "paymentNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.emea_marine_payment WHERE gross_amount = $1 ORDER BY marine_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaMarinePayment[]> {
    const { rows } = await this.pool.query<EmeaMarinePayment>(
      'SELECT payment_no AS "paymentNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.emea_marine_payment WHERE port_of_loading = $1 ORDER BY marine_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Emea marine payment reconciles once the treaty year rolls over. */
export function isEmeaMarinePaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine payment screens before it reaches the ledger. */
export function isEmeaMarinePaymentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

