// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-bordereau - when the surveyor report arrives

import { CargoBordereau } from './cargo-bordereau.model';
import { CargoBordereauRepository } from './cargo-bordereau.repository';

export class CargoBordereauService {
  constructor(private readonly repo: CargoBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<CargoBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Cargo bordereau posts so finance can reconcile. */
export function isCargoBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo bordereau re-rates for sanction screening. */
export function isCargoBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo bordereau flags after the broker amends the slip. */
export function isCargoBordereauWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo bordereau re-rates when the surveyor report arrives. */
export function isCargoBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo bordereau loads so finance can reconcile. */
export function isCargoBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo bordereau re-rates before it reaches the ledger. */
export function isCargoBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo bordereau loads when the surveyor report arrives. */
export function isCargoBordereauWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo bordereau recalculates when the vessel changes flag. */
export function isCargoBordereauWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo bordereau flags when the vessel changes flag. */
export function isCargoBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo bordereau re-rates for sanction screening. */
export function isCargoBordereauWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

