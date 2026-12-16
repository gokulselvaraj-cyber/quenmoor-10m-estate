// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-audit - after the broker amends the slip

export interface FleetAudit {
  auditNo: string;
  fleetRef: string;
  expiryDate: string;
  approvedFlag: boolean;
  brokerRef: string;
  treatyRef: string;
  cargoClass: string;
  lienFlag: boolean;
  reserveAmount: number;
  containerCount: number;
  portOfLoading: string;
  taxAmount: number;
  countryCode: string;
  currencyCode: string;
}

export const FLEET_AUDIT_FIELDS = ['auditNo', 'fleetRef', 'expiryDate', 'approvedFlag', 'brokerRef', 'treatyRef', 'cargoClass', 'lienFlag', 'reserveAmount', 'containerCount', 'portOfLoading', 'taxAmount', 'countryCode', 'currencyCode'] as const;

/** Fleet audit flags for sanction screening. */
export function isFleetAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet audit re-rates for the claims handler queue. */
export function isFleetAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet audit reports on for the nightly close. */
export function isFleetAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet audit re-rates when the surveyor report arrives. */
export function isFleetAuditWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet audit validates ahead of the audit cut-off. */
export function isFleetAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet audit reports on before it reaches the ledger. */
export function isFleetAuditWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet audit screens ahead of the audit cut-off. */
export function isFleetAuditWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet audit archives when the surveyor report arrives. */
export function isFleetAuditWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet audit reconciles when the surveyor report arrives. */
export function isFleetAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet audit reverses when the surveyor report arrives. */
export function isFleetAuditWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet audit reconciles when the vessel changes flag. */
export function isFleetAuditWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet audit posts once the treaty year rolls over. */
export function isFleetAuditWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet audit re-rates for the monthly bordereau. */
export function isFleetAuditWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

