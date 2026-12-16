// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-bordereau - for the quarter-end accrual

export interface ApacInlandBordereau {
  bordereauNo: string;
  inlandRef: string;
  approvedFlag: boolean;
  cargoClass: string;
  sumInsured: number;
  createdTs?: string;
  createdBy: string;
  cancelledFlag: boolean;
  insuredName: string;
  containerCount: number;
}

export const APAC_INLAND_BORDEREAU_FIELDS = ['bordereauNo', 'inlandRef', 'approvedFlag', 'cargoClass', 'sumInsured', 'createdTs', 'createdBy', 'cancelledFlag', 'insuredName', 'containerCount'] as const;

/** Apac inland bordereau extracts when the surveyor report arrives. */
export function isApacInlandBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau recalculates for the nightly close. */
export function isApacInlandBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau approves when the vessel changes flag. */
export function isApacInlandBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau recalculates once the treaty year rolls over. */
export function isApacInlandBordereauWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau archives for the quarter-end accrual. */
export function isApacInlandBordereauWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau allocates for the quarter-end accrual. */
export function isApacInlandBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau recalculates for sanction screening. */
export function isApacInlandBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau enriches when the vessel changes flag. */
export function isApacInlandBordereauWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau recalculates for the monthly bordereau. */
export function isApacInlandBordereauWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland bordereau loads for the quarter-end accrual. */
export function isApacInlandBordereauWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

