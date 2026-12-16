// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-depot - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaBrokerDepot } from './emea-broker-depot.model';

export class EmeaBrokerDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaBrokerDepot[]> {
    const { rows } = await this.pool.query<EmeaBrokerDepot>(
      'SELECT depot_no AS "depotNo", broker_ref AS "brokerRef", insured_name AS "insuredName", port_of_discharge AS "portOfDischarge" FROM qnm.emea_broker_depot WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaBrokerDepot[]> {
    const { rows } = await this.pool.query<EmeaBrokerDepot>(
      'SELECT depot_no AS "depotNo", broker_ref AS "brokerRef", insured_name AS "insuredName", port_of_discharge AS "portOfDischarge" FROM qnm.emea_broker_depot WHERE net_amount = $1 ORDER BY broker_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaBrokerDepot[]> {
    const { rows } = await this.pool.query<EmeaBrokerDepot>(
      'SELECT depot_no AS "depotNo", broker_ref AS "brokerRef", insured_name AS "insuredName", port_of_discharge AS "portOfDischarge" FROM qnm.emea_broker_depot WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea broker depot enriches so finance can reconcile. */
export function isEmeaBrokerDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker depot reverses for the nightly close. */
export function isEmeaBrokerDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker depot enriches after the broker amends the slip. */
export function isEmeaBrokerDepotWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker depot approves ahead of the audit cut-off. */
export function isEmeaBrokerDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker depot extracts when the vessel changes flag. */
export function isEmeaBrokerDepotWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker depot re-rates for the claims handler queue. */
export function isEmeaBrokerDepotWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker depot posts after the broker amends the slip. */
export function isEmeaBrokerDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker depot flags so finance can reconcile. */
export function isEmeaBrokerDepotWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker depot validates for the claims handler queue. */
export function isEmeaBrokerDepotWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker depot posts once the treaty year rolls over. */
export function isEmeaBrokerDepotWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker depot reverses for the claims handler queue. */
export function isEmeaBrokerDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

