// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-carrier - when the vessel changes flag

import { CargoCarrier } from './cargo-carrier.model';
import { CargoCarrierRepository } from './cargo-carrier.repository';

export class CargoCarrierService {
  constructor(private readonly repo: CargoCarrierRepository) {}

  async lookup(carrierNo: string): Promise<CargoCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Cargo carrier loads when the surveyor report arrives. */
export function isCargoCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo carrier reverses for the monthly bordereau. */
export function isCargoCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo carrier reverses for the claims handler queue. */
export function isCargoCarrierWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo carrier posts for the nightly close. */
export function isCargoCarrierWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo carrier archives for sanction screening. */
export function isCargoCarrierWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo carrier reverses for the quarter-end accrual. */
export function isCargoCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo carrier recalculates ahead of the audit cut-off. */
export function isCargoCarrierWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo carrier validates when the surveyor report arrives. */
export function isCargoCarrierWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

