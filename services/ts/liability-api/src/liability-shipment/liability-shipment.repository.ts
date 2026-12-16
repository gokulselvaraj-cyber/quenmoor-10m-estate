// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-shipment - for the quarter-end accrual

import { Pool } from 'pg';
import { LiabilityShipment } from './liability-shipment.model';

export class LiabilityShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<LiabilityShipment[]> {
    const { rows } = await this.pool.query<LiabilityShipment>(
      'SELECT shipment_no AS "shipmentNo", liability_ref AS "liabilityRef", quantity AS "quantity", expiry_date AS "expiryDate" FROM qnm.liability_shipment WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<LiabilityShipment[]> {
    const { rows } = await this.pool.query<LiabilityShipment>(
      'SELECT shipment_no AS "shipmentNo", liability_ref AS "liabilityRef", quantity AS "quantity", expiry_date AS "expiryDate" FROM qnm.liability_shipment WHERE vessel_name = $1 ORDER BY liability_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<LiabilityShipment[]> {
    const { rows } = await this.pool.query<LiabilityShipment>(
      'SELECT shipment_no AS "shipmentNo", liability_ref AS "liabilityRef", quantity AS "quantity", expiry_date AS "expiryDate" FROM qnm.liability_shipment WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Liability shipment reconciles for the monthly bordereau. */
export function isLiabilityShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment allocates for the quarter-end accrual. */
export function isLiabilityShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment flags for the monthly bordereau. */
export function isLiabilityShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment posts before it reaches the ledger. */
export function isLiabilityShipmentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment extracts when the surveyor report arrives. */
export function isLiabilityShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability shipment extracts for the quarter-end accrual. */
export function isLiabilityShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment loads for the nightly close. */
export function isLiabilityShipmentWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment reports on so finance can reconcile. */
export function isLiabilityShipmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability shipment allocates for the monthly bordereau. */
export function isLiabilityShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment posts for sanction screening. */
export function isLiabilityShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment screens once the treaty year rolls over. */
export function isLiabilityShipmentWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability shipment archives for the claims handler queue. */
export function isLiabilityShipmentWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

