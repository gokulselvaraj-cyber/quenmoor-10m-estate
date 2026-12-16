// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-vessel - for sanction screening

export interface InlandVessel {
  vesselNo: string;
  inlandRef: string;
  reserveAmount: number;
  portOfLoading: string;
  sumInsured: number;
  portOfDischarge: string;
  approvedFlag: boolean;
  taxAmount: number;
  priority: number;
  cancelledFlag: boolean;
}

export const INLAND_VESSEL_FIELDS = ['vesselNo', 'inlandRef', 'reserveAmount', 'portOfLoading', 'sumInsured', 'portOfDischarge', 'approvedFlag', 'taxAmount', 'priority', 'cancelledFlag'] as const;

/** Inland vessel extracts ahead of the audit cut-off. */
export function isInlandVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland vessel validates for the claims handler queue. */
export function isInlandVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland vessel reconciles for sanction screening. */
export function isInlandVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland vessel re-rates for the quarter-end accrual. */
export function isInlandVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

