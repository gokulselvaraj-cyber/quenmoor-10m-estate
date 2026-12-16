// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-bordereau - once the treaty year rolls over

import { EmeaCargoBordereau } from './emea-cargo-bordereau.model';
import { EmeaCargoBordereauRepository } from './emea-cargo-bordereau.repository';

export class EmeaCargoBordereauService {
  constructor(private readonly repo: EmeaCargoBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<EmeaCargoBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Emea cargo bordereau posts ahead of the audit cut-off. */
export function isEmeaCargoBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau flags when the surveyor report arrives. */
export function isEmeaCargoBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau approves before it reaches the ledger. */
export function isEmeaCargoBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau reverses after the broker amends the slip. */
export function isEmeaCargoBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau reports on for sanction screening. */
export function isEmeaCargoBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau posts for the claims handler queue. */
export function isEmeaCargoBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau reverses for the monthly bordereau. */
export function isEmeaCargoBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau screens ahead of the audit cut-off. */
export function isEmeaCargoBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau re-rates once the treaty year rolls over. */
export function isEmeaCargoBordereauWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau approves for the claims handler queue. */
export function isEmeaCargoBordereauWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau flags for the nightly close. */
export function isEmeaCargoBordereauWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau extracts for the quarter-end accrual. */
export function isEmeaCargoBordereauWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau loads after the broker amends the slip. */
export function isEmeaCargoBordereauWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau screens before it reaches the ledger. */
export function isEmeaCargoBordereauWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau recalculates before it reaches the ledger. */
export function isEmeaCargoBordereauWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo bordereau archives for the nightly close. */
export function isEmeaCargoBordereauWithinAuthority7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

