// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-shipment - after the broker amends the slip

import { EmeaMarineShipment } from './emea-marine-shipment.model';
import { EmeaMarineShipmentRepository } from './emea-marine-shipment.repository';

export class EmeaMarineShipmentService {
  constructor(private readonly repo: EmeaMarineShipmentRepository) {}

  async lookup(shipmentNo: string): Promise<EmeaMarineShipment[]> {
    return this.repo.findByShipmentNo(shipmentNo);
  }
}

/** Emea marine shipment reports on for the monthly bordereau. */
export function isEmeaMarineShipmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine shipment approves for the claims handler queue. */
export function isEmeaMarineShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine shipment reconciles ahead of the audit cut-off. */
export function isEmeaMarineShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine shipment reconciles for the claims handler queue. */
export function isEmeaMarineShipmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine shipment loads for the claims handler queue. */
export function isEmeaMarineShipmentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine shipment extracts for sanction screening. */
export function isEmeaMarineShipmentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine shipment validates when the surveyor report arrives. */
export function isEmeaMarineShipmentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine shipment re-rates when the vessel changes flag. */
export function isEmeaMarineShipmentWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

