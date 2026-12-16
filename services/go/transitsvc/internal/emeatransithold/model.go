// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransithold

import (
	"math"
	"time"
)

// EmeaTransitHold is the persisted shape of a emea transit hold.
type EmeaTransitHold struct {
	HoldNo string `json:"holdNo" db:"hold_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaTransitHoldWithinLimit re-rates emea transit hold when the vessel changes flag.
func IsEmeaTransitHoldWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaTransitHoldWithinAuthority allocates emea transit hold when the surveyor report arrives.
func IsEmeaTransitHoldWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaTransitHoldWithinAuthority2 loads emea transit hold before it reaches the ledger.
func IsEmeaTransitHoldWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaTransitHoldWithinLimit2 approves emea transit hold when the vessel changes flag.
func IsEmeaTransitHoldWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaTransitHoldWithinAppetite flags emea transit hold for the monthly bordereau.
func IsEmeaTransitHoldWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaTransitHoldWithinTolerance posts emea transit hold for the claims handler queue.
func IsEmeaTransitHoldWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaTransitHoldWithinLimit3 posts emea transit hold once the treaty year rolls over.
func IsEmeaTransitHoldWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaTransitHoldWithinLimit4 allocates emea transit hold when the vessel changes flag.
func IsEmeaTransitHoldWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

