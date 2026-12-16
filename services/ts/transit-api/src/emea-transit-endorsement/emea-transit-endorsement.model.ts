// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-endorsement - after the broker amends the slip

export interface EmeaTransitEndorsement {
  endorsementNo: string;
  transitRef: string;
  portOfDischarge: string;
  vesselName: string;
  remarks: string;
  perilCode: string;
  deductibleAmount: number;
  currencyCode: string;
  updatedTs?: string;
  sumInsured: number;
  cargoClass: string;
  brokerRef: string;
}

export const EMEA_TRANSIT_ENDORSEMENT_FIELDS = ['endorsementNo', 'transitRef', 'portOfDischarge', 'vesselName', 'remarks', 'perilCode', 'deductibleAmount', 'currencyCode', 'updatedTs', 'sumInsured', 'cargoClass', 'brokerRef'] as const;

/** Emea transit endorsement approves for sanction screening. */
export function isEmeaTransitEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement approves ahead of the audit cut-off. */
export function isEmeaTransitEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement enriches after the broker amends the slip. */
export function isEmeaTransitEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement screens when the vessel changes flag. */
export function isEmeaTransitEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement validates for the claims handler queue. */
export function isEmeaTransitEndorsementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement posts once the treaty year rolls over. */
export function isEmeaTransitEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement flags for sanction screening. */
export function isEmeaTransitEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement reverses for the claims handler queue. */
export function isEmeaTransitEndorsementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit endorsement extracts for the claims handler queue. */
export function isEmeaTransitEndorsementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

