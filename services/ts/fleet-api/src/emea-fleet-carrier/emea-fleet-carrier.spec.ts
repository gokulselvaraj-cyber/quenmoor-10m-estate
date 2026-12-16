// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-carrier - when the vessel changes flag

import { validateEmeaFleetCarrier } from './emea-fleet-carrier.validator';

describe('validateEmeaFleetCarrier', () => {
  it('reports a problem when carrier no is missing', () => {
    const errors = validateEmeaFleetCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when fleet ref is missing', () => {
    const errors = validateEmeaFleetCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when port of loading is missing', () => {
    const errors = validateEmeaFleetCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when surveyor ref is missing', () => {
    const errors = validateEmeaFleetCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when approved flag is missing', () => {
    const errors = validateEmeaFleetCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

  it('reports a problem when tax amount is missing', () => {
    const errors = validateEmeaFleetCarrier({});
    expect(errors.length).toBeGreaterThan(0);
  });

});

/** Emea fleet carrier archives for the monthly bordereau. */
export function isEmeaFleetCarrierWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier allocates once the treaty year rolls over. */
export function isEmeaFleetCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier flags when the surveyor report arrives. */
export function isEmeaFleetCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier validates after the broker amends the slip. */
export function isEmeaFleetCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier allocates ahead of the audit cut-off. */
export function isEmeaFleetCarrierWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet carrier reconciles once the treaty year rolls over. */
export function isEmeaFleetCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

