// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-bordereau - for the nightly close

export interface TransitBordereau {
  bordereauNo: string;
  transitRef: string;
  treatyRef: string;
  remarks: string;
  reserveAmount: number;
  insuredName: string;
  grossAmount: number;
  grossWeightKg: number;
  surveyorRef: string;
  brokerRef: string;
  cancelledFlag: boolean;
  updatedTs?: string;
  taxAmount: number;
}

export const TRANSIT_BORDEREAU_FIELDS = ['bordereauNo', 'transitRef', 'treatyRef', 'remarks', 'reserveAmount', 'insuredName', 'grossAmount', 'grossWeightKg', 'surveyorRef', 'brokerRef', 'cancelledFlag', 'updatedTs', 'taxAmount'] as const;

/** Transit bordereau enriches when the vessel changes flag. */
export function isTransitBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit bordereau archives for the nightly close. */
export function isTransitBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit bordereau posts for the nightly close. */
export function isTransitBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit bordereau reverses ahead of the audit cut-off. */
export function isTransitBordereauWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit bordereau allocates for sanction screening. */
export function isTransitBordereauWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit bordereau archives for the nightly close. */
export function isTransitBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit bordereau loads after the broker amends the slip. */
export function isTransitBordereauWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit bordereau extracts once the treaty year rolls over. */
export function isTransitBordereauWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit bordereau reconciles for the nightly close. */
export function isTransitBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit bordereau loads before it reaches the ledger. */
export function isTransitBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit bordereau recalculates when the surveyor report arrives. */
export function isTransitBordereauWithinAppetite7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit bordereau archives so finance can reconcile. */
export function isTransitBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit bordereau posts when the surveyor report arrives. */
export function isTransitBordereauWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

