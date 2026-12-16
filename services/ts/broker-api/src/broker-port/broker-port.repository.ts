// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-port - when the surveyor report arrives

import { Pool } from 'pg';
import { BrokerPort } from './broker-port.model';

export class BrokerPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<BrokerPort[]> {
    const { rows } = await this.pool.query<BrokerPort>(
      'SELECT port_no AS "portNo", broker_ref AS "brokerRef", lien_flag AS "lienFlag", cargo_class AS "cargoClass" FROM qnm.broker_port WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<BrokerPort[]> {
    const { rows } = await this.pool.query<BrokerPort>(
      'SELECT port_no AS "portNo", broker_ref AS "brokerRef", lien_flag AS "lienFlag", cargo_class AS "cargoClass" FROM qnm.broker_port WHERE net_amount = $1 ORDER BY broker_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByPortNo(portNo: string): Promise<BrokerPort[]> {
    const { rows } = await this.pool.query<BrokerPort>(
      'SELECT port_no AS "portNo", broker_ref AS "brokerRef", lien_flag AS "lienFlag", cargo_class AS "cargoClass" FROM qnm.broker_port WHERE port_no = $1 ORDER BY broker_ref LIMIT 500',
      [portNo],
    );
    return rows;
  }

}

/** Broker port reverses so finance can reconcile. */
export function isBrokerPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port allocates once the treaty year rolls over. */
export function isBrokerPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker port re-rates for sanction screening. */
export function isBrokerPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker port reverses for sanction screening. */
export function isBrokerPortWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker port enriches when the surveyor report arrives. */
export function isBrokerPortWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port extracts for the claims handler queue. */
export function isBrokerPortWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker port re-rates for the nightly close. */
export function isBrokerPortWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port archives when the surveyor report arrives. */
export function isBrokerPortWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker port posts for the claims handler queue. */
export function isBrokerPortWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker port allocates once the treaty year rolls over. */
export function isBrokerPortWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port reverses before it reaches the ledger. */
export function isBrokerPortWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port re-rates after the broker amends the slip. */
export function isBrokerPortWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

