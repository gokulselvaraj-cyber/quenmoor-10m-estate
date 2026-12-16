// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-audit - when the surveyor report arrives

export interface EmeaFleetAudit {
  auditNo: string;
  fleetRef: string;
  currencyCode: string;
  quantity: number;
  insuredName: string;
  settlementDate: string;
  cargoClass: string;
  priority: number;
  containerCount: number;
  remarks: string;
  countryCode: string;
  voyageRef: string;
  taxAmount: number;
}

export const EMEA_FLEET_AUDIT_FIELDS = ['auditNo', 'fleetRef', 'currencyCode', 'quantity', 'insuredName', 'settlementDate', 'cargoClass', 'priority', 'containerCount', 'remarks', 'countryCode', 'voyageRef', 'taxAmount'] as const;

/** Emea fleet audit approves once the treaty year rolls over. */
export function isEmeaFleetAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet audit reverses after the broker amends the slip. */
export function isEmeaFleetAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet audit validates for the nightly close. */
export function isEmeaFleetAuditWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet audit recalculates ahead of the audit cut-off. */
export function isEmeaFleetAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet audit flags for the claims handler queue. */
export function isEmeaFleetAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet audit approves for the monthly bordereau. */
export function isEmeaFleetAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet audit reports on when the vessel changes flag. */
export function isEmeaFleetAuditWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet audit enriches for the claims handler queue. */
export function isEmeaFleetAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet audit archives ahead of the audit cut-off. */
export function isEmeaFleetAuditWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet audit reverses when the surveyor report arrives. */
export function isEmeaFleetAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet audit reports on for the monthly bordereau. */
export function isEmeaFleetAuditWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet audit extracts for the monthly bordereau. */
export function isEmeaFleetAuditWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet audit reconciles for the monthly bordereau. */
export function isEmeaFleetAuditWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

