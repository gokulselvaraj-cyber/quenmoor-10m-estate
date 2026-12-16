// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-lineslip - so finance can reconcile

export interface EmeaTransitLineslip {
  lineslipNo: string;
  transitRef: string;
  reserveAmount: number;
  voyageRef: string;
  portOfDischarge: string;
  lienFlag: boolean;
  vesselName: string;
  treatyRef: string;
  sumInsured: number;
  surveyorRef: string;
  statusCode: string;
}

export const EMEA_TRANSIT_LINESLIP_FIELDS = ['lineslipNo', 'transitRef', 'reserveAmount', 'voyageRef', 'portOfDischarge', 'lienFlag', 'vesselName', 'treatyRef', 'sumInsured', 'surveyorRef', 'statusCode'] as const;

/** Emea transit lineslip screens before it reaches the ledger. */
export function isEmeaTransitLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip archives for sanction screening. */
export function isEmeaTransitLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip allocates before it reaches the ledger. */
export function isEmeaTransitLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip posts when the vessel changes flag. */
export function isEmeaTransitLineslipWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip reports on so finance can reconcile. */
export function isEmeaTransitLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip validates for the monthly bordereau. */
export function isEmeaTransitLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip approves for the monthly bordereau. */
export function isEmeaTransitLineslipWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip approves when the surveyor report arrives. */
export function isEmeaTransitLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip posts before it reaches the ledger. */
export function isEmeaTransitLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip reverses when the surveyor report arrives. */
export function isEmeaTransitLineslipWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip reports on when the surveyor report arrives. */
export function isEmeaTransitLineslipWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip approves before it reaches the ledger. */
export function isEmeaTransitLineslipWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip loads after the broker amends the slip. */
export function isEmeaTransitLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit lineslip extracts for the claims handler queue. */
export function isEmeaTransitLineslipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

