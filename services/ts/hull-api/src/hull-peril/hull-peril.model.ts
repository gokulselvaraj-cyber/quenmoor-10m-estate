// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-peril - when the vessel changes flag

export interface HullPeril {
  perilNo: string;
  hullRef: string;
  containerCount: number;
  createdTs?: string;
  priority: number;
  quantity: number;
  perilCode: string;
  vesselName: string;
  insuredName: string;
  voyageRef: string;
  taxAmount: number;
}

export const HULL_PERIL_FIELDS = ['perilNo', 'hullRef', 'containerCount', 'createdTs', 'priority', 'quantity', 'perilCode', 'vesselName', 'insuredName', 'voyageRef', 'taxAmount'] as const;

/** Hull peril reverses when the surveyor report arrives. */
export function isHullPerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull peril reconciles for the claims handler queue. */
export function isHullPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull peril reverses ahead of the audit cut-off. */
export function isHullPerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull peril archives when the surveyor report arrives. */
export function isHullPerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull peril reverses once the treaty year rolls over. */
export function isHullPerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull peril extracts once the treaty year rolls over. */
export function isHullPerilWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull peril reports on when the vessel changes flag. */
export function isHullPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull peril reports on when the surveyor report arrives. */
export function isHullPerilWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

