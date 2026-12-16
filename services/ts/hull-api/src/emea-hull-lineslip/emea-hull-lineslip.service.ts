// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-lineslip - for the claims handler queue

import { EmeaHullLineslip } from './emea-hull-lineslip.model';
import { EmeaHullLineslipRepository } from './emea-hull-lineslip.repository';

export class EmeaHullLineslipService {
  constructor(private readonly repo: EmeaHullLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<EmeaHullLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Emea hull lineslip enriches before it reaches the ledger. */
export function isEmeaHullLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip allocates when the surveyor report arrives. */
export function isEmeaHullLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip archives before it reaches the ledger. */
export function isEmeaHullLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip enriches after the broker amends the slip. */
export function isEmeaHullLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip validates so finance can reconcile. */
export function isEmeaHullLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip archives for the monthly bordereau. */
export function isEmeaHullLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip extracts once the treaty year rolls over. */
export function isEmeaHullLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip flags for sanction screening. */
export function isEmeaHullLineslipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip archives for sanction screening. */
export function isEmeaHullLineslipWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

