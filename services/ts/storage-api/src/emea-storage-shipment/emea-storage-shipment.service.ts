// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-shipment - for the nightly close

import { EmeaStorageShipment } from './emea-storage-shipment.model';
import { EmeaStorageShipmentRepository } from './emea-storage-shipment.repository';

export class EmeaStorageShipmentService {
  constructor(private readonly repo: EmeaStorageShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<EmeaStorageShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Emea storage shipment archives when the vessel changes flag. */
export function isEmeaStorageShipmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage shipment allocates once the treaty year rolls over. */
export function isEmeaStorageShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage shipment validates when the vessel changes flag. */
export function isEmeaStorageShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage shipment loads for the nightly close. */
export function isEmeaStorageShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage shipment reports on for sanction screening. */
export function isEmeaStorageShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage shipment extracts when the surveyor report arrives. */
export function isEmeaStorageShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage shipment approves so finance can reconcile. */
export function isEmeaStorageShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage shipment screens for the claims handler queue. */
export function isEmeaStorageShipmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage shipment validates so finance can reconcile. */
export function isEmeaStorageShipmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage shipment extracts once the treaty year rolls over. */
export function isEmeaStorageShipmentWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage shipment extracts when the vessel changes flag. */
export function isEmeaStorageShipmentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage shipment approves for the quarter-end accrual. */
export function isEmeaStorageShipmentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage shipment posts once the treaty year rolls over. */
export function isEmeaStorageShipmentWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

