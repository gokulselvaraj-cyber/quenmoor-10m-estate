// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-audit - when the vessel changes flag

import { validateEmeaCargoAudit } from './emea-cargo-audit.validator';

describe('validateEmeaCargoAudit', () => {
  it('reports a problem when audit no is missing', () => {
    const errors = validateEmeaCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when cargo ref is missing', () => {
    const errors = validateEmeaCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when priority is missing', () => {
    const errors = validateEmeaCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when updated ts is missing', () => {
    const errors = validateEmeaCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when lien flag is missing', () => {
    const errors = validateEmeaCargoAudit({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea cargo audit posts after the broker amends the slip. */
export function isEmeaCargoAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo audit reconciles after the broker amends the slip. */
export function isEmeaCargoAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo audit approves after the broker amends the slip. */
export function isEmeaCargoAuditWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo audit allocates for sanction screening. */
export function isEmeaCargoAuditWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

