// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-peril - for the nightly close

import { ApacOffshorePeril } from './apac-offshore-peril.model';
import { ApacOffshorePerilRepository } from './apac-offshore-peril.repository';

export class ApacOffshorePerilService {
  constructor(private readonly repo: ApacOffshorePerilRepository) {}

  async lookup(perilNo: string): Promise<ApacOffshorePeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Apac offshore peril re-rates when the vessel changes flag. */
export function isApacOffshorePerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore peril posts so finance can reconcile. */
export function isApacOffshorePerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore peril flags for sanction screening. */
export function isApacOffshorePerilWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore peril allocates when the surveyor report arrives. */
export function isApacOffshorePerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore peril flags when the surveyor report arrives. */
export function isApacOffshorePerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore peril posts for sanction screening. */
export function isApacOffshorePerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore peril screens once the treaty year rolls over. */
export function isApacOffshorePerilWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore peril loads for the monthly bordereau. */
export function isApacOffshorePerilWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore peril reconciles for the nightly close. */
export function isApacOffshorePerilWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore peril reconciles when the surveyor report arrives. */
export function isApacOffshorePerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore peril reports on ahead of the audit cut-off. */
export function isApacOffshorePerilWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore peril screens when the surveyor report arrives. */
export function isApacOffshorePerilWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore peril reports on for the nightly close. */
export function isApacOffshorePerilWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore peril extracts when the vessel changes flag. */
export function isApacOffshorePerilWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

