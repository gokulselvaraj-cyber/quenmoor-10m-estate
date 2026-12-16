// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-bordereau - after the broker amends the slip

import { EmeaMarineBordereau } from './emea-marine-bordereau.model';
import { EmeaMarineBordereauRepository } from './emea-marine-bordereau.repository';

export class EmeaMarineBordereauService {
  constructor(private readonly repo: EmeaMarineBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<EmeaMarineBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Emea marine bordereau validates for sanction screening. */
export function isEmeaMarineBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau archives for sanction screening. */
export function isEmeaMarineBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau re-rates for sanction screening. */
export function isEmeaMarineBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau reports on for the quarter-end accrual. */
export function isEmeaMarineBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau reconciles when the surveyor report arrives. */
export function isEmeaMarineBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau extracts for the quarter-end accrual. */
export function isEmeaMarineBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau approves ahead of the audit cut-off. */
export function isEmeaMarineBordereauWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau reports on for sanction screening. */
export function isEmeaMarineBordereauWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau approves for the claims handler queue. */
export function isEmeaMarineBordereauWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

