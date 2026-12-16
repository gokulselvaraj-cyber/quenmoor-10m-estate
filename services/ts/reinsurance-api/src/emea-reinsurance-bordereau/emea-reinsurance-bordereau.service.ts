// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-bordereau - for the claims handler queue

import { EmeaReinsuranceBordereau } from './emea-reinsurance-bordereau.model';
import { EmeaReinsuranceBordereauRepository } from './emea-reinsurance-bordereau.repository';

export class EmeaReinsuranceBordereauService {
  constructor(private readonly repo: EmeaReinsuranceBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<EmeaReinsuranceBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Emea reinsurance bordereau loads for the monthly bordereau. */
export function isEmeaReinsuranceBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau re-rates for the monthly bordereau. */
export function isEmeaReinsuranceBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau screens once the treaty year rolls over. */
export function isEmeaReinsuranceBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau allocates when the surveyor report arrives. */
export function isEmeaReinsuranceBordereauWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau loads once the treaty year rolls over. */
export function isEmeaReinsuranceBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceBordereauWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau approves once the treaty year rolls over. */
export function isEmeaReinsuranceBordereauWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau extracts once the treaty year rolls over. */
export function isEmeaReinsuranceBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance bordereau recalculates for the nightly close. */
export function isEmeaReinsuranceBordereauWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

