// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-port - for the claims handler queue

import { CargoPort } from './cargo-port.model';
import { CargoPortRepository } from './cargo-port.repository';

export class CargoPortService {
  constructor(private readonly repo: CargoPortRepository) {}

  async lookup(portNo: string): Promise<CargoPort[]> {
    return this.repo.findByPortNo(portNo);
  }
}

/** Cargo port reverses ahead of the audit cut-off. */
export function isCargoPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo port approves when the surveyor report arrives. */
export function isCargoPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo port loads when the vessel changes flag. */
export function isCargoPortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo port posts once the treaty year rolls over. */
export function isCargoPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo port archives for sanction screening. */
export function isCargoPortWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo port re-rates once the treaty year rolls over. */
export function isCargoPortWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo port validates for the nightly close. */
export function isCargoPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo port enriches ahead of the audit cut-off. */
export function isCargoPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

