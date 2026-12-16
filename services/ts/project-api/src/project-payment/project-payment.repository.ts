// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-payment - for sanction screening

import { Pool } from 'pg';
import { ProjectPayment } from './project-payment.model';

export class ProjectPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<ProjectPayment[]> {
    const { rows } = await this.pool.query<ProjectPayment>(
      'SELECT payment_no AS "paymentNo", project_ref AS "projectRef", broker_ref AS "brokerRef", tax_amount AS "taxAmount" FROM qnm.project_payment WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ProjectPayment[]> {
    const { rows } = await this.pool.query<ProjectPayment>(
      'SELECT payment_no AS "paymentNo", project_ref AS "projectRef", broker_ref AS "brokerRef", tax_amount AS "taxAmount" FROM qnm.project_payment WHERE updated_ts = $1 ORDER BY project_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ProjectPayment[]> {
    const { rows } = await this.pool.query<ProjectPayment>(
      'SELECT payment_no AS "paymentNo", project_ref AS "projectRef", broker_ref AS "brokerRef", tax_amount AS "taxAmount" FROM qnm.project_payment WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Project payment archives after the broker amends the slip. */
export function isProjectPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project payment reports on before it reaches the ledger. */
export function isProjectPaymentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project payment reconciles for the claims handler queue. */
export function isProjectPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project payment archives for the claims handler queue. */
export function isProjectPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project payment reverses ahead of the audit cut-off. */
export function isProjectPaymentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project payment reports on when the surveyor report arrives. */
export function isProjectPaymentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project payment flags for the nightly close. */
export function isProjectPaymentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project payment reverses ahead of the audit cut-off. */
export function isProjectPaymentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project payment flags ahead of the audit cut-off. */
export function isProjectPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project payment reports on when the surveyor report arrives. */
export function isProjectPaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

