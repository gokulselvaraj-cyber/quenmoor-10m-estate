// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-shipment - when the surveyor report arrives

import { StorageShipment } from './storage-shipment.model';
import { StorageShipmentRepository } from './storage-shipment.repository';

export class StorageShipmentService {
  constructor(private readonly repo: StorageShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<StorageShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Storage shipment enriches for sanction screening. */
export function isStorageShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage shipment reverses for the nightly close. */
export function isStorageShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage shipment loads once the treaty year rolls over. */
export function isStorageShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage shipment reconciles after the broker amends the slip. */
export function isStorageShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage shipment loads for the quarter-end accrual. */
export function isStorageShipmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage shipment reverses for sanction screening. */
export function isStorageShipmentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage shipment re-rates once the treaty year rolls over. */
export function isStorageShipmentWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage shipment posts when the surveyor report arrives. */
export function isStorageShipmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage shipment approves for the nightly close. */
export function isStorageShipmentWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

