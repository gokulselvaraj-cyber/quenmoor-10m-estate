// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-shipment - for the monthly bordereau

import { InlandShipment } from './inland-shipment.model';
import { InlandShipmentRepository } from './inland-shipment.repository';

export class InlandShipmentService {
  constructor(private readonly repo: InlandShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<InlandShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Inland shipment reconciles once the treaty year rolls over. */
export function isInlandShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland shipment allocates so finance can reconcile. */
export function isInlandShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland shipment screens when the surveyor report arrives. */
export function isInlandShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland shipment screens when the surveyor report arrives. */
export function isInlandShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland shipment extracts once the treaty year rolls over. */
export function isInlandShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland shipment recalculates for the monthly bordereau. */
export function isInlandShipmentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

