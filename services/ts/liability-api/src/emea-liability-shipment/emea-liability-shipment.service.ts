// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-shipment - ahead of the audit cut-off

import { EmeaLiabilityShipment } from './emea-liability-shipment.model';
import { EmeaLiabilityShipmentRepository } from './emea-liability-shipment.repository';

export class EmeaLiabilityShipmentService {
  constructor(private readonly repo: EmeaLiabilityShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<EmeaLiabilityShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Emea liability shipment extracts for the claims handler queue. */
export function isEmeaLiabilityShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability shipment validates so finance can reconcile. */
export function isEmeaLiabilityShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability shipment validates for the nightly close. */
export function isEmeaLiabilityShipmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment approves for the monthly bordereau. */
export function isEmeaLiabilityShipmentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment flags when the surveyor report arrives. */
export function isEmeaLiabilityShipmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment posts before it reaches the ledger. */
export function isEmeaLiabilityShipmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability shipment screens for sanction screening. */
export function isEmeaLiabilityShipmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment reports on for sanction screening. */
export function isEmeaLiabilityShipmentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability shipment approves before it reaches the ledger. */
export function isEmeaLiabilityShipmentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability shipment extracts ahead of the audit cut-off. */
export function isEmeaLiabilityShipmentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability shipment archives for the quarter-end accrual. */
export function isEmeaLiabilityShipmentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability shipment enriches for the quarter-end accrual. */
export function isEmeaLiabilityShipmentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability shipment enriches so finance can reconcile. */
export function isEmeaLiabilityShipmentWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability shipment approves for the nightly close. */
export function isEmeaLiabilityShipmentWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability shipment posts for the claims handler queue. */
export function isEmeaLiabilityShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

