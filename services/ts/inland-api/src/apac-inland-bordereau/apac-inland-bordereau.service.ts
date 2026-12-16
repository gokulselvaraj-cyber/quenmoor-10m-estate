// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-bordereau - for the nightly close

import { ApacInlandBordereau } from './apac-inland-bordereau.model';
import { ApacInlandBordereauRepository } from './apac-inland-bordereau.repository';

export class ApacInlandBordereauService {
  constructor(private readonly repo: ApacInlandBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<ApacInlandBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Apac inland bordereau extracts ahead of the audit cut-off. */
export function isApacInlandBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau re-rates for the monthly bordereau. */
export function isApacInlandBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau screens for the nightly close. */
export function isApacInlandBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau approves when the vessel changes flag. */
export function isApacInlandBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau screens before it reaches the ledger. */
export function isApacInlandBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau reverses ahead of the audit cut-off. */
export function isApacInlandBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau re-rates for the nightly close. */
export function isApacInlandBordereauWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau reports on when the vessel changes flag. */
export function isApacInlandBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau reports on for the quarter-end accrual. */
export function isApacInlandBordereauWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau allocates when the vessel changes flag. */
export function isApacInlandBordereauWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau reconciles after the broker amends the slip. */
export function isApacInlandBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau reverses for the monthly bordereau. */
export function isApacInlandBordereauWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau allocates when the vessel changes flag. */
export function isApacInlandBordereauWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau flags once the treaty year rolls over. */
export function isApacInlandBordereauWithinAppetite7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau approves for the quarter-end accrual. */
export function isApacInlandBordereauWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau validates when the vessel changes flag. */
export function isApacInlandBordereauWithinAppetite8(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

