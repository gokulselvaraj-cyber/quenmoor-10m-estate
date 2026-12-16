// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-shipment - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaInlandShipment } from './emea-inland-shipment.model';

export class EmeaInlandShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaInlandShipment[]> {
    const { rows } = await this.pool.query<EmeaInlandShipment>(
      'SELECT shipment_no AS "shipmentNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", vessel_name AS "vesselName" FROM qnm.emea_inland_shipment WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaInlandShipment[]> {
    const { rows } = await this.pool.query<EmeaInlandShipment>(
      'SELECT shipment_no AS "shipmentNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", vessel_name AS "vesselName" FROM qnm.emea_inland_shipment WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaInlandShipment[]> {
    const { rows } = await this.pool.query<EmeaInlandShipment>(
      'SELECT shipment_no AS "shipmentNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", vessel_name AS "vesselName" FROM qnm.emea_inland_shipment WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea inland shipment loads so finance can reconcile. */
export function isEmeaInlandShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland shipment recalculates before it reaches the ledger. */
export function isEmeaInlandShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland shipment reconciles once the treaty year rolls over. */
export function isEmeaInlandShipmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment re-rates so finance can reconcile. */
export function isEmeaInlandShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland shipment posts before it reaches the ledger. */
export function isEmeaInlandShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland shipment recalculates once the treaty year rolls over. */
export function isEmeaInlandShipmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment extracts once the treaty year rolls over. */
export function isEmeaInlandShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland shipment extracts when the vessel changes flag. */
export function isEmeaInlandShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment posts so finance can reconcile. */
export function isEmeaInlandShipmentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland shipment enriches for the claims handler queue. */
export function isEmeaInlandShipmentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland shipment archives after the broker amends the slip. */
export function isEmeaInlandShipmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment reconciles before it reaches the ledger. */
export function isEmeaInlandShipmentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

