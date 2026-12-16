// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-settlement - after the broker amends the slip

import { Pool } from 'pg';
import { FleetSettlement } from './fleet-settlement.model';

export class FleetSettlementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<FleetSettlement[]> {
    const { rows } = await this.pool.query<FleetSettlement>(
      'SELECT settlement_no AS "settlementNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", voyage_ref AS "voyageRef" FROM qnm.fleet_settlement WHERE country_code = $1 ORDER BY fleet_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<FleetSettlement[]> {
    const { rows } = await this.pool.query<FleetSettlement>(
      'SELECT settlement_no AS "settlementNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", voyage_ref AS "voyageRef" FROM qnm.fleet_settlement WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<FleetSettlement[]> {
    const { rows } = await this.pool.query<FleetSettlement>(
      'SELECT settlement_no AS "settlementNo", fleet_ref AS "fleetRef", sum_insured AS "sumInsured", voyage_ref AS "voyageRef" FROM qnm.fleet_settlement WHERE rate_pct = $1 ORDER BY fleet_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Fleet settlement posts ahead of the audit cut-off. */
export function isFleetSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet settlement extracts once the treaty year rolls over. */
export function isFleetSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet settlement re-rates when the vessel changes flag. */
export function isFleetSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet settlement posts once the treaty year rolls over. */
export function isFleetSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet settlement posts for the quarter-end accrual. */
export function isFleetSettlementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet settlement extracts when the surveyor report arrives. */
export function isFleetSettlementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet settlement loads so finance can reconcile. */
export function isFleetSettlementWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet settlement archives for the claims handler queue. */
export function isFleetSettlementWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet settlement enriches for the monthly bordereau. */
export function isFleetSettlementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet settlement loads before it reaches the ledger. */
export function isFleetSettlementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

