// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-depot - for the claims handler queue

import { Pool } from 'pg';
import { ApacBrokerDepot } from './apac-broker-depot.model';

export class ApacBrokerDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ApacBrokerDepot[]> {
    const { rows } = await this.pool.query<ApacBrokerDepot>(
      'SELECT depot_no AS "depotNo", broker_ref AS "brokerRef", insured_name AS "insuredName", port_of_discharge AS "portOfDischarge" FROM qnm.apac_broker_depot WHERE reserve_amount = $1 ORDER BY broker_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacBrokerDepot[]> {
    const { rows } = await this.pool.query<ApacBrokerDepot>(
      'SELECT depot_no AS "depotNo", broker_ref AS "brokerRef", insured_name AS "insuredName", port_of_discharge AS "portOfDischarge" FROM qnm.apac_broker_depot WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacBrokerDepot[]> {
    const { rows } = await this.pool.query<ApacBrokerDepot>(
      'SELECT depot_no AS "depotNo", broker_ref AS "brokerRef", insured_name AS "insuredName", port_of_discharge AS "portOfDischarge" FROM qnm.apac_broker_depot WHERE settlement_date = $1 ORDER BY broker_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Apac broker depot flags ahead of the audit cut-off. */
export function isApacBrokerDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker depot screens for the claims handler queue. */
export function isApacBrokerDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker depot reverses for sanction screening. */
export function isApacBrokerDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker depot loads for the quarter-end accrual. */
export function isApacBrokerDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker depot loads so finance can reconcile. */
export function isApacBrokerDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker depot screens after the broker amends the slip. */
export function isApacBrokerDepotWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

