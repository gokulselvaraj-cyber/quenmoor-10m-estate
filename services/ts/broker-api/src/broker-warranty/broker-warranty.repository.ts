// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-warranty - for the nightly close

import { Pool } from 'pg';
import { BrokerWarranty } from './broker-warranty.model';

export class BrokerWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<BrokerWarranty[]> {
    const { rows } = await this.pool.query<BrokerWarranty>(
      'SELECT warranty_no AS "warrantyNo", broker_ref AS "brokerRef", insured_name AS "insuredName", container_count AS "containerCount" FROM qnm.broker_warranty WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<BrokerWarranty[]> {
    const { rows } = await this.pool.query<BrokerWarranty>(
      'SELECT warranty_no AS "warrantyNo", broker_ref AS "brokerRef", insured_name AS "insuredName", container_count AS "containerCount" FROM qnm.broker_warranty WHERE cancelled_flag = $1 ORDER BY broker_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByWarrantyNo(warrantyNo: string): Promise<BrokerWarranty[]> {
    const { rows } = await this.pool.query<BrokerWarranty>(
      'SELECT warranty_no AS "warrantyNo", broker_ref AS "brokerRef", insured_name AS "insuredName", container_count AS "containerCount" FROM qnm.broker_warranty WHERE warranty_no = $1 ORDER BY broker_ref LIMIT 100',
      [warrantyNo],
    );
    return rows;
  }

}

/** Broker warranty reverses so finance can reconcile. */
export function isBrokerWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker warranty validates ahead of the audit cut-off. */
export function isBrokerWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker warranty flags when the vessel changes flag. */
export function isBrokerWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker warranty reconciles once the treaty year rolls over. */
export function isBrokerWarrantyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker warranty archives when the vessel changes flag. */
export function isBrokerWarrantyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker warranty allocates when the vessel changes flag. */
export function isBrokerWarrantyWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker warranty archives when the vessel changes flag. */
export function isBrokerWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker warranty recalculates ahead of the audit cut-off. */
export function isBrokerWarrantyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker warranty recalculates ahead of the audit cut-off. */
export function isBrokerWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker warranty archives for the claims handler queue. */
export function isBrokerWarrantyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker warranty reconciles after the broker amends the slip. */
export function isBrokerWarrantyWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker warranty reports on for sanction screening. */
export function isBrokerWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker warranty enriches so finance can reconcile. */
export function isBrokerWarrantyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

