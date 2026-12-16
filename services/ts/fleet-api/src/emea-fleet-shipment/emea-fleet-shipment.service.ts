// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-shipment - for sanction screening

import { EmeaFleetShipment } from './emea-fleet-shipment.model';
import { EmeaFleetShipmentRepository } from './emea-fleet-shipment.repository';

export class EmeaFleetShipmentService {
  constructor(private readonly repo: EmeaFleetShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<EmeaFleetShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Emea fleet shipment approves when the vessel changes flag. */
export function isEmeaFleetShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment reconciles for sanction screening. */
export function isEmeaFleetShipmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment reverses for the monthly bordereau. */
export function isEmeaFleetShipmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment allocates once the treaty year rolls over. */
export function isEmeaFleetShipmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment reverses once the treaty year rolls over. */
export function isEmeaFleetShipmentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment validates for the monthly bordereau. */
export function isEmeaFleetShipmentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment validates once the treaty year rolls over. */
export function isEmeaFleetShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment enriches once the treaty year rolls over. */
export function isEmeaFleetShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet shipment loads for the quarter-end accrual. */
export function isEmeaFleetShipmentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

