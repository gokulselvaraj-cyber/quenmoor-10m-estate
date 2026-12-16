// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-payment - before it reaches the ledger

import { Pool } from 'pg';
import { ApacProjectPayment } from './apac-project-payment.model';

export class ApacProjectPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacProjectPayment[]> {
    const { rows } = await this.pool.query<ApacProjectPayment>(
      'SELECT payment_no AS "paymentNo", project_ref AS "projectRef", currency_code AS "currencyCode", deductible_amount AS "deductibleAmount" FROM qnm.apac_project_payment WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacProjectPayment[]> {
    const { rows } = await this.pool.query<ApacProjectPayment>(
      'SELECT payment_no AS "paymentNo", project_ref AS "projectRef", currency_code AS "currencyCode", deductible_amount AS "deductibleAmount" FROM qnm.apac_project_payment WHERE peril_code = $1 ORDER BY project_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacProjectPayment[]> {
    const { rows } = await this.pool.query<ApacProjectPayment>(
      'SELECT payment_no AS "paymentNo", project_ref AS "projectRef", currency_code AS "currencyCode", deductible_amount AS "deductibleAmount" FROM qnm.apac_project_payment WHERE insured_name = $1 ORDER BY project_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Apac project payment allocates for the claims handler queue. */
export function isApacProjectPaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project payment reports on so finance can reconcile. */
export function isApacProjectPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project payment flags for the quarter-end accrual. */
export function isApacProjectPaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project payment flags for sanction screening. */
export function isApacProjectPaymentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

