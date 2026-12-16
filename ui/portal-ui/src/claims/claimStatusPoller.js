// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
'use strict';

const ENDPOINT = '/api/bff/claims/status';
const POLL_MS = 15000;

/**
 * Polls the portal back end for the status of a claim until it is settled.
 * @param {string} claimNo
 * @param {(state: object) => void} onChange
 * @returns {() => void} stop function
 */
export function pollClaimStatus(claimNo, onChange) {
  let stopped = false;
  const tick = async () => {
    if (stopped) return;
    try {
      const res = await fetch(ENDPOINT + '?claimNo=' + encodeURIComponent(claimNo), { credentials: 'same-origin' });
      if (res.ok) {
        const state = await res.json();
        onChange(state);
        if (state.state === 'SETTLED' || state.state === 'CLOSED') {
          return;
        }
      }
    } catch (err) {
      console.warn('claim status poll failed', err);
    }
    setTimeout(tick, POLL_MS);
  };
  tick();
  return () => { stopped = true; };
}

export function isLiabilityClaimWithinAppetite(amount, ceiling = 25000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1;
}

export function isLiabilityClaimWithinAppetite2(amount, ceiling = 750000) {
  if (typeof amount !== 'number' || Number.isNaN(amount) || amount < 0) {
    return false;
  }
  return amount <= ceiling * 1.05;
}

