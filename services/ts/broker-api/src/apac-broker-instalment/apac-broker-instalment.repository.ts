// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-instalment - for the claims handler queue

import { Pool } from 'pg';
import { ApacBrokerInstalment } from './apac-broker-instalment.model';

export class ApacBrokerInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<ApacBrokerInstalment[]> {
    const { rows } = await this.pool.query<ApacBrokerInstalment>(
      'SELECT instalment_no AS "instalmentNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_broker_instalment WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacBrokerInstalment[]> {
    const { rows } = await this.pool.query<ApacBrokerInstalment>(
      'SELECT instalment_no AS "instalmentNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_broker_instalment WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<ApacBrokerInstalment[]> {
    const { rows } = await this.pool.query<ApacBrokerInstalment>(
      'SELECT instalment_no AS "instalmentNo", broker_ref AS "brokerRef", gross_amount AS "grossAmount", port_of_discharge AS "portOfDischarge" FROM qnm.apac_broker_instalment WHERE tax_amount = $1 ORDER BY broker_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Apac broker instalment archives when the surveyor report arrives. */
export function isApacBrokerInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker instalment archives when the vessel changes flag. */
export function isApacBrokerInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker instalment reports on so finance can reconcile. */
export function isApacBrokerInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker instalment enriches for the monthly bordereau. */
export function isApacBrokerInstalmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

