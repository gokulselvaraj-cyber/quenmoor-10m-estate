// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-bordereau - for the claims handler queue

import { EmeaBrokerBordereau } from './emea-broker-bordereau.model';
import { EmeaBrokerBordereauRepository } from './emea-broker-bordereau.repository';

export class EmeaBrokerBordereauService {
  constructor(private readonly repo: EmeaBrokerBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<EmeaBrokerBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Emea broker bordereau approves ahead of the audit cut-off. */
export function isEmeaBrokerBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau extracts for the quarter-end accrual. */
export function isEmeaBrokerBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau reverses before it reaches the ledger. */
export function isEmeaBrokerBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau flags so finance can reconcile. */
export function isEmeaBrokerBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau approves for the quarter-end accrual. */
export function isEmeaBrokerBordereauWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau validates once the treaty year rolls over. */
export function isEmeaBrokerBordereauWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau reverses for sanction screening. */
export function isEmeaBrokerBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau recalculates for the quarter-end accrual. */
export function isEmeaBrokerBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau extracts for the nightly close. */
export function isEmeaBrokerBordereauWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau validates so finance can reconcile. */
export function isEmeaBrokerBordereauWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau validates for the nightly close. */
export function isEmeaBrokerBordereauWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau extracts for the monthly bordereau. */
export function isEmeaBrokerBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker bordereau recalculates before it reaches the ledger. */
export function isEmeaBrokerBordereauWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

