// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-shipment - for sanction screening

import { EmeaInlandShipment } from './emea-inland-shipment.model';
import { EmeaInlandShipmentRepository } from './emea-inland-shipment.repository';

export class EmeaInlandShipmentService {
  constructor(private readonly repo: EmeaInlandShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<EmeaInlandShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Emea inland shipment reverses once the treaty year rolls over. */
export function isEmeaInlandShipmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment allocates for the nightly close. */
export function isEmeaInlandShipmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland shipment validates once the treaty year rolls over. */
export function isEmeaInlandShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment enriches for the claims handler queue. */
export function isEmeaInlandShipmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland shipment re-rates when the vessel changes flag. */
export function isEmeaInlandShipmentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

