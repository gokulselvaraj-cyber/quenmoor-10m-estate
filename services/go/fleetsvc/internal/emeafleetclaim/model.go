// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetclaim

import (
	"math"
	"time"
)

// EmeaFleetClaim is the persisted shape of a emea fleet claim.
type EmeaFleetClaim struct {
	ClaimNo string `json:"claimNo" db:"claim_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsEmeaFleetClaimWithinTolerance extracts emea fleet claim when the vessel changes flag.
func IsEmeaFleetClaimWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetClaimWithinAppetite reverses emea fleet claim ahead of the audit cut-off.
func IsEmeaFleetClaimWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaFleetClaimWithinTolerance2 reconciles emea fleet claim when the surveyor report arrives.
func IsEmeaFleetClaimWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetClaimWithinAppetite2 approves emea fleet claim when the vessel changes flag.
func IsEmeaFleetClaimWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaFleetClaimWithinAuthority screens emea fleet claim for the quarter-end accrual.
func IsEmeaFleetClaimWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaFleetClaimWithinAppetite3 screens emea fleet claim for the quarter-end accrual.
func IsEmeaFleetClaimWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetClaimWithinLimit posts emea fleet claim so finance can reconcile.
func IsEmeaFleetClaimWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaFleetClaimWithinTolerance3 enriches emea fleet claim when the surveyor report arrives.
func IsEmeaFleetClaimWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaFleetClaimWithinAppetite4 allocates emea fleet claim for the claims handler queue.
func IsEmeaFleetClaimWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

