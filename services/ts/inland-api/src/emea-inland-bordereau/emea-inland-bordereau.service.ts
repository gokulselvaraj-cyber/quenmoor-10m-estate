// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-bordereau - ahead of the audit cut-off

import { EmeaInlandBordereau } from './emea-inland-bordereau.model';
import { EmeaInlandBordereauRepository } from './emea-inland-bordereau.repository';

export class EmeaInlandBordereauService {
  constructor(private readonly repo: EmeaInlandBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<EmeaInlandBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Emea inland bordereau loads once the treaty year rolls over. */
export function isEmeaInlandBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau recalculates once the treaty year rolls over. */
export function isEmeaInlandBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau flags once the treaty year rolls over. */
export function isEmeaInlandBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau allocates so finance can reconcile. */
export function isEmeaInlandBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau screens when the surveyor report arrives. */
export function isEmeaInlandBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau approves for the nightly close. */
export function isEmeaInlandBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau archives for the monthly bordereau. */
export function isEmeaInlandBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau re-rates for the monthly bordereau. */
export function isEmeaInlandBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau validates once the treaty year rolls over. */
export function isEmeaInlandBordereauWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau reports on for the quarter-end accrual. */
export function isEmeaInlandBordereauWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau enriches for the nightly close. */
export function isEmeaInlandBordereauWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland bordereau recalculates when the vessel changes flag. */
export function isEmeaInlandBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

