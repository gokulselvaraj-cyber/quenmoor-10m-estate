// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-bordereau - ahead of the audit cut-off

import { EmeaFleetBordereau } from './emea-fleet-bordereau.model';
import { EmeaFleetBordereauRepository } from './emea-fleet-bordereau.repository';

export class EmeaFleetBordereauService {
  constructor(private readonly repo: EmeaFleetBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<EmeaFleetBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Emea fleet bordereau reverses for the monthly bordereau. */
export function isEmeaFleetBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau posts once the treaty year rolls over. */
export function isEmeaFleetBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau approves once the treaty year rolls over. */
export function isEmeaFleetBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau re-rates ahead of the audit cut-off. */
export function isEmeaFleetBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau validates when the vessel changes flag. */
export function isEmeaFleetBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau enriches when the vessel changes flag. */
export function isEmeaFleetBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau reconciles for the claims handler queue. */
export function isEmeaFleetBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau recalculates before it reaches the ledger. */
export function isEmeaFleetBordereauWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau enriches before it reaches the ledger. */
export function isEmeaFleetBordereauWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau approves after the broker amends the slip. */
export function isEmeaFleetBordereauWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau enriches ahead of the audit cut-off. */
export function isEmeaFleetBordereauWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau allocates for the claims handler queue. */
export function isEmeaFleetBordereauWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

