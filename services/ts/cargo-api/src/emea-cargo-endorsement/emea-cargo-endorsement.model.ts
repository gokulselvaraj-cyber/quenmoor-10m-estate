// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-endorsement - for the monthly bordereau

export interface EmeaCargoEndorsement {
  endorsementNo: string;
  cargoRef: string;
  currencyCode: string;
  contactEmail: string;
  expiryDate: string;
  brokerRef: string;
  vesselName: string;
  reserveAmount: number;
  grossWeightKg: number;
  insuredName: string;
  sumInsured: number;
  createdBy: string;
}

export const EMEA_CARGO_ENDORSEMENT_FIELDS = ['endorsementNo', 'cargoRef', 'currencyCode', 'contactEmail', 'expiryDate', 'brokerRef', 'vesselName', 'reserveAmount', 'grossWeightKg', 'insuredName', 'sumInsured', 'createdBy'] as const;

/** Emea cargo endorsement re-rates after the broker amends the slip. */
export function isEmeaCargoEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement reports on once the treaty year rolls over. */
export function isEmeaCargoEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement enriches for the nightly close. */
export function isEmeaCargoEndorsementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement screens once the treaty year rolls over. */
export function isEmeaCargoEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement allocates when the surveyor report arrives. */
export function isEmeaCargoEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement re-rates when the vessel changes flag. */
export function isEmeaCargoEndorsementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement reconciles for the monthly bordereau. */
export function isEmeaCargoEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement re-rates once the treaty year rolls over. */
export function isEmeaCargoEndorsementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement screens after the broker amends the slip. */
export function isEmeaCargoEndorsementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement re-rates for the claims handler queue. */
export function isEmeaCargoEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement posts for the monthly bordereau. */
export function isEmeaCargoEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement archives so finance can reconcile. */
export function isEmeaCargoEndorsementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo endorsement recalculates after the broker amends the slip. */
export function isEmeaCargoEndorsementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

