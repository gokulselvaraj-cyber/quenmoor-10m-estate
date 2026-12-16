// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-shipment - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaLiabilityShipment } from './emea-liability-shipment.model';

export class EmeaLiabilityShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByShipmentNo(shipmentNo: string): Promise<EmeaLiabilityShipment[]> {
    const { rows } = await this.pool.query<EmeaLiabilityShipment>(
      'SELECT shipment_no AS "shipmentNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.emea_liability_shipment WHERE shipment_no = $1 ORDER BY liability_ref LIMIT 100',
      [shipmentNo],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaLiabilityShipment[]> {
    const { rows } = await this.pool.query<EmeaLiabilityShipment>(
      'SELECT shipment_no AS "shipmentNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.emea_liability_shipment WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaLiabilityShipment[]> {
    const { rows } = await this.pool.query<EmeaLiabilityShipment>(
      'SELECT shipment_no AS "shipmentNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", gross_amount AS "grossAmount" FROM qnm.emea_liability_shipment WHERE cargo_class = $1 ORDER BY liability_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea liability shipment reports on once the treaty year rolls over. */
export function isEmeaLiabilityShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability shipment enriches after the broker amends the slip. */
export function isEmeaLiabilityShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability shipment loads so finance can reconcile. */
export function isEmeaLiabilityShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability shipment reconciles for the monthly bordereau. */
export function isEmeaLiabilityShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment approves for the claims handler queue. */
export function isEmeaLiabilityShipmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability shipment screens when the surveyor report arrives. */
export function isEmeaLiabilityShipmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability shipment allocates before it reaches the ledger. */
export function isEmeaLiabilityShipmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability shipment approves when the vessel changes flag. */
export function isEmeaLiabilityShipmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability shipment reverses for the monthly bordereau. */
export function isEmeaLiabilityShipmentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

