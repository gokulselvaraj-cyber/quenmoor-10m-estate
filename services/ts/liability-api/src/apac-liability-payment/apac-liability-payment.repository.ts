// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-payment - for the claims handler queue

import { Pool } from 'pg';
import { ApacLiabilityPayment } from './apac-liability-payment.model';

export class ApacLiabilityPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<ApacLiabilityPayment[]> {
    const { rows } = await this.pool.query<ApacLiabilityPayment>(
      'SELECT payment_no AS "paymentNo", liability_ref AS "liabilityRef", port_of_loading AS "portOfLoading", lien_flag AS "lienFlag" FROM qnm.apac_liability_payment WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByPaymentNo(paymentNo: string): Promise<ApacLiabilityPayment[]> {
    const { rows } = await this.pool.query<ApacLiabilityPayment>(
      'SELECT payment_no AS "paymentNo", liability_ref AS "liabilityRef", port_of_loading AS "portOfLoading", lien_flag AS "lienFlag" FROM qnm.apac_liability_payment WHERE payment_no = $1 ORDER BY liability_ref LIMIT 500',
      [paymentNo],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacLiabilityPayment[]> {
    const { rows } = await this.pool.query<ApacLiabilityPayment>(
      'SELECT payment_no AS "paymentNo", liability_ref AS "liabilityRef", port_of_loading AS "portOfLoading", lien_flag AS "lienFlag" FROM qnm.apac_liability_payment WHERE lien_flag = $1 ORDER BY liability_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Apac liability payment re-rates once the treaty year rolls over. */
export function isApacLiabilityPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability payment posts once the treaty year rolls over. */
export function isApacLiabilityPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability payment approves for sanction screening. */
export function isApacLiabilityPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

