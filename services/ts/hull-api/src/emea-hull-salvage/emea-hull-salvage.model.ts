// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-salvage - ahead of the audit cut-off

export interface EmeaHullSalvage {
  salvageNo: string;
  hullRef: string;
  perilCode: string;
  expiryDate: string;
  priority: number;
  lineCount: number;
  updatedTs?: string;
  ratePct: number;
  createdBy: string;
  surveyorRef: string;
}

export const EMEA_HULL_SALVAGE_FIELDS = ['salvageNo', 'hullRef', 'perilCode', 'expiryDate', 'priority', 'lineCount', 'updatedTs', 'ratePct', 'createdBy', 'surveyorRef'] as const;

/** Emea hull salvage extracts for the claims handler queue. */
export function isEmeaHullSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull salvage reconciles for sanction screening. */
export function isEmeaHullSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull salvage validates ahead of the audit cut-off. */
export function isEmeaHullSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull salvage enriches ahead of the audit cut-off. */
export function isEmeaHullSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

