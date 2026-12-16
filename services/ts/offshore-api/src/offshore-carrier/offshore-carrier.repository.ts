// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-carrier - before it reaches the ledger

import { Pool } from 'pg';
import { OffshoreCarrier } from './offshore-carrier.model';

export class OffshoreCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<OffshoreCarrier[]> {
    const { rows } = await this.pool.query<OffshoreCarrier>(
      'SELECT carrier_no AS "carrierNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", cargo_class AS "cargoClass" FROM qnm.offshore_carrier WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<OffshoreCarrier[]> {
    const { rows } = await this.pool.query<OffshoreCarrier>(
      'SELECT carrier_no AS "carrierNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", cargo_class AS "cargoClass" FROM qnm.offshore_carrier WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<OffshoreCarrier[]> {
    const { rows } = await this.pool.query<OffshoreCarrier>(
      'SELECT carrier_no AS "carrierNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", cargo_class AS "cargoClass" FROM qnm.offshore_carrier WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Offshore carrier enriches so finance can reconcile. */
export function isOffshoreCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore carrier extracts when the vessel changes flag. */
export function isOffshoreCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore carrier reports on when the surveyor report arrives. */
export function isOffshoreCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore carrier posts once the treaty year rolls over. */
export function isOffshoreCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore carrier reports on for the monthly bordereau. */
export function isOffshoreCarrierWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore carrier approves for the monthly bordereau. */
export function isOffshoreCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore carrier approves before it reaches the ledger. */
export function isOffshoreCarrierWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore carrier extracts ahead of the audit cut-off. */
export function isOffshoreCarrierWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore carrier validates when the vessel changes flag. */
export function isOffshoreCarrierWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore carrier recalculates ahead of the audit cut-off. */
export function isOffshoreCarrierWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore carrier recalculates ahead of the audit cut-off. */
export function isOffshoreCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore carrier validates for the quarter-end accrual. */
export function isOffshoreCarrierWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore carrier archives for the claims handler queue. */
export function isOffshoreCarrierWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

