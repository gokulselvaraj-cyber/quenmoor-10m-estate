// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-bordereau - before it reaches the ledger

export interface LiabilityBordereau {
  bordereauNo: string;
  liabilityRef: string;
  expiryDate: string;
  contactEmail: string;
  deductibleAmount: number;
  cargoClass: string;
  quantity: number;
  updatedTs?: string;
  reserveAmount: number;
  brokerRef: string;
  remarks: string;
  voyageRef: string;
}

export const LIABILITY_BORDEREAU_FIELDS = ['bordereauNo', 'liabilityRef', 'expiryDate', 'contactEmail', 'deductibleAmount', 'cargoClass', 'quantity', 'updatedTs', 'reserveAmount', 'brokerRef', 'remarks', 'voyageRef'] as const;

/** Liability bordereau extracts when the surveyor report arrives. */
export function isLiabilityBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability bordereau approves for sanction screening. */
export function isLiabilityBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau re-rates for the monthly bordereau. */
export function isLiabilityBordereauWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability bordereau validates for the nightly close. */
export function isLiabilityBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau reports on after the broker amends the slip. */
export function isLiabilityBordereauWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability bordereau reverses once the treaty year rolls over. */
export function isLiabilityBordereauWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability bordereau posts for the monthly bordereau. */
export function isLiabilityBordereauWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability bordereau approves for the monthly bordereau. */
export function isLiabilityBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability bordereau reports on when the vessel changes flag. */
export function isLiabilityBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau allocates when the vessel changes flag. */
export function isLiabilityBordereauWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability bordereau approves ahead of the audit cut-off. */
export function isLiabilityBordereauWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability bordereau enriches for the nightly close. */
export function isLiabilityBordereauWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability bordereau reports on before it reaches the ledger. */
export function isLiabilityBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau validates when the surveyor report arrives. */
export function isLiabilityBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

