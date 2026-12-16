// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-bordereau - for sanction screening

export interface ApacStorageBordereau {
  bordereauNo: string;
  storageRef: string;
  vesselName: string;
  contactEmail: string;
  treatyRef: string;
  portOfDischarge: string;
  portOfLoading: string;
  lienFlag: boolean;
  reserveAmount: number;
  expiryDate: string;
  insuredName: string;
  deductibleAmount: number;
  taxAmount: number;
}

export const APAC_STORAGE_BORDEREAU_FIELDS = ['bordereauNo', 'storageRef', 'vesselName', 'contactEmail', 'treatyRef', 'portOfDischarge', 'portOfLoading', 'lienFlag', 'reserveAmount', 'expiryDate', 'insuredName', 'deductibleAmount', 'taxAmount'] as const;

/** Apac storage bordereau reverses for sanction screening. */
export function isApacStorageBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau reconciles ahead of the audit cut-off. */
export function isApacStorageBordereauWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau reconciles when the surveyor report arrives. */
export function isApacStorageBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau extracts for the quarter-end accrual. */
export function isApacStorageBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau loads when the surveyor report arrives. */
export function isApacStorageBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau allocates ahead of the audit cut-off. */
export function isApacStorageBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau posts when the surveyor report arrives. */
export function isApacStorageBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau archives for the claims handler queue. */
export function isApacStorageBordereauWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau extracts for the quarter-end accrual. */
export function isApacStorageBordereauWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau approves for the nightly close. */
export function isApacStorageBordereauWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau reverses for the monthly bordereau. */
export function isApacStorageBordereauWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau reverses when the vessel changes flag. */
export function isApacStorageBordereauWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau reverses for the quarter-end accrual. */
export function isApacStorageBordereauWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

