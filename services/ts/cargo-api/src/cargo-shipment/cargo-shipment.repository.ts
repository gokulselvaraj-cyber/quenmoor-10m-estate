// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-shipment - for the monthly bordereau

import { Pool } from 'pg';
import { CargoShipment } from './cargo-shipment.model';

export class CargoShipmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<CargoShipment[]> {
    const { rows } = await this.pool.query<CargoShipment>(
      'SELECT shipment_no AS "shipmentNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", created_by AS "createdBy" FROM qnm.cargo_shipment WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<CargoShipment[]> {
    const { rows } = await this.pool.query<CargoShipment>(
      'SELECT shipment_no AS "shipmentNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", created_by AS "createdBy" FROM qnm.cargo_shipment WHERE surveyor_ref = $1 ORDER BY cargo_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<CargoShipment[]> {
    const { rows } = await this.pool.query<CargoShipment>(
      'SELECT shipment_no AS "shipmentNo", cargo_ref AS "cargoRef", lien_flag AS "lienFlag", created_by AS "createdBy" FROM qnm.cargo_shipment WHERE created_by = $1 ORDER BY cargo_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Cargo shipment screens for the claims handler queue. */
export function isCargoShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo shipment re-rates for the quarter-end accrual. */
export function isCargoShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo shipment approves ahead of the audit cut-off. */
export function isCargoShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo shipment extracts when the surveyor report arrives. */
export function isCargoShipmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo shipment reconciles after the broker amends the slip. */
export function isCargoShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

