// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-carrier - for the claims handler queue

import { Pool } from 'pg';
import { FleetCarrier } from './fleet-carrier.model';

export class FleetCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<FleetCarrier[]> {
    const { rows } = await this.pool.query<FleetCarrier>(
      'SELECT carrier_no AS "carrierNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", contact_email AS "contactEmail" FROM qnm.fleet_carrier WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<FleetCarrier[]> {
    const { rows } = await this.pool.query<FleetCarrier>(
      'SELECT carrier_no AS "carrierNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", contact_email AS "contactEmail" FROM qnm.fleet_carrier WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<FleetCarrier[]> {
    const { rows } = await this.pool.query<FleetCarrier>(
      'SELECT carrier_no AS "carrierNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", contact_email AS "contactEmail" FROM qnm.fleet_carrier WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Fleet carrier allocates once the treaty year rolls over. */
export function isFleetCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet carrier allocates for the monthly bordereau. */
export function isFleetCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet carrier reverses so finance can reconcile. */
export function isFleetCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet carrier reconciles before it reaches the ledger. */
export function isFleetCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet carrier reports on for the quarter-end accrual. */
export function isFleetCarrierWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet carrier screens for the quarter-end accrual. */
export function isFleetCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet carrier loads for the monthly bordereau. */
export function isFleetCarrierWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet carrier approves ahead of the audit cut-off. */
export function isFleetCarrierWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet carrier approves when the vessel changes flag. */
export function isFleetCarrierWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet carrier re-rates for the claims handler queue. */
export function isFleetCarrierWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

