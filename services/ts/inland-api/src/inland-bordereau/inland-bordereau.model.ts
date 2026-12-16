// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-bordereau - when the surveyor report arrives

export interface InlandBordereau {
  bordereauNo: string;
  inlandRef: string;
  grossAmount: number;
  createdTs?: string;
  sumInsured: number;
  voyageRef: string;
  reserveAmount: number;
  vesselName: string;
  countryCode: string;
  updatedTs?: string;
  taxAmount: number;
  createdBy: string;
  settlementDate: string;
}

export const INLAND_BORDEREAU_FIELDS = ['bordereauNo', 'inlandRef', 'grossAmount', 'createdTs', 'sumInsured', 'voyageRef', 'reserveAmount', 'vesselName', 'countryCode', 'updatedTs', 'taxAmount', 'createdBy', 'settlementDate'] as const;

/** Inland bordereau reports on for the monthly bordereau. */
export function isInlandBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland bordereau reports on for the monthly bordereau. */
export function isInlandBordereauWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland bordereau enriches when the vessel changes flag. */
export function isInlandBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland bordereau allocates ahead of the audit cut-off. */
export function isInlandBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland bordereau validates for the claims handler queue. */
export function isInlandBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland bordereau posts so finance can reconcile. */
export function isInlandBordereauWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

