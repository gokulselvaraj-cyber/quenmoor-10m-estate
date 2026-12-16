// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-lineslip - for sanction screening

export interface InlandLineslip {
  lineslipNo: string;
  inlandRef: string;
  approvedFlag: boolean;
  priority: number;
  brokerRef: string;
  statusCode: string;
  cancelledFlag: boolean;
  lineCount: number;
  netAmount: number;
}

export const INLAND_LINESLIP_FIELDS = ['lineslipNo', 'inlandRef', 'approvedFlag', 'priority', 'brokerRef', 'statusCode', 'cancelledFlag', 'lineCount', 'netAmount'] as const;

/** Inland lineslip flags when the surveyor report arrives. */
export function isInlandLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland lineslip flags for the claims handler queue. */
export function isInlandLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland lineslip recalculates before it reaches the ledger. */
export function isInlandLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland lineslip extracts when the surveyor report arrives. */
export function isInlandLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland lineslip validates for sanction screening. */
export function isInlandLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

