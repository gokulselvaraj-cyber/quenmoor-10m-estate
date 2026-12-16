// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-shipment - for the claims handler queue

import { CargoShipment } from './cargo-shipment.model';
import { CargoShipmentRepository } from './cargo-shipment.repository';

export class CargoShipmentService {
  constructor(private readonly repo: CargoShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<CargoShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Cargo shipment recalculates before it reaches the ledger. */
export function isCargoShipmentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo shipment approves for the monthly bordereau. */
export function isCargoShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo shipment reports on once the treaty year rolls over. */
export function isCargoShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo shipment archives before it reaches the ledger. */
export function isCargoShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo shipment re-rates for the quarter-end accrual. */
export function isCargoShipmentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo shipment validates ahead of the audit cut-off. */
export function isCargoShipmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

