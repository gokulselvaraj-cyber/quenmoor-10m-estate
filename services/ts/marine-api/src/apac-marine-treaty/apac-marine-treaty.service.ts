// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-treaty - when the surveyor report arrives

import { ApacMarineTreaty } from './apac-marine-treaty.model';
import { ApacMarineTreatyRepository } from './apac-marine-treaty.repository';

export class ApacMarineTreatyService {
  constructor(private readonly repo: ApacMarineTreatyRepository) {}

  async lookup(treatyNo: string): Promise<ApacMarineTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Apac marine treaty reconciles once the treaty year rolls over. */
export function isApacMarineTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine treaty screens when the vessel changes flag. */
export function isApacMarineTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine treaty reports on before it reaches the ledger. */
export function isApacMarineTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine treaty recalculates for sanction screening. */
export function isApacMarineTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine treaty enriches for sanction screening. */
export function isApacMarineTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine treaty flags for the monthly bordereau. */
export function isApacMarineTreatyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine treaty enriches for the nightly close. */
export function isApacMarineTreatyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine treaty flags for the claims handler queue. */
export function isApacMarineTreatyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine treaty reverses once the treaty year rolls over. */
export function isApacMarineTreatyWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine treaty archives for the monthly bordereau. */
export function isApacMarineTreatyWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine treaty loads for sanction screening. */
export function isApacMarineTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine treaty reverses for sanction screening. */
export function isApacMarineTreatyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

