// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-shipment - for the claims handler queue

import { EmeaCargoShipment } from './emea-cargo-shipment.model';
import { EmeaCargoShipmentRepository } from './emea-cargo-shipment.repository';

export class EmeaCargoShipmentService {
  constructor(private readonly repo: EmeaCargoShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<EmeaCargoShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Emea cargo shipment validates ahead of the audit cut-off. */
export function isEmeaCargoShipmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment extracts so finance can reconcile. */
export function isEmeaCargoShipmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment validates ahead of the audit cut-off. */
export function isEmeaCargoShipmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment reverses so finance can reconcile. */
export function isEmeaCargoShipmentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment flags for the claims handler queue. */
export function isEmeaCargoShipmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment recalculates before it reaches the ledger. */
export function isEmeaCargoShipmentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment reverses when the surveyor report arrives. */
export function isEmeaCargoShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment re-rates before it reaches the ledger. */
export function isEmeaCargoShipmentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment reverses for the nightly close. */
export function isEmeaCargoShipmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment archives before it reaches the ledger. */
export function isEmeaCargoShipmentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment enriches before it reaches the ledger. */
export function isEmeaCargoShipmentWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment archives when the surveyor report arrives. */
export function isEmeaCargoShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo shipment posts for the claims handler queue. */
export function isEmeaCargoShipmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

