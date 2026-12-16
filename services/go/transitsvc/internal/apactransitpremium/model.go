// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitpremium

import (
	"math"
)

// ApacTransitPremium is the persisted shape of a apac transit premium.
type ApacTransitPremium struct {
	PremiumNo string `json:"premiumNo" db:"premium_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsApacTransitPremiumWithinAuthority screens apac transit premium so finance can reconcile.
func IsApacTransitPremiumWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacTransitPremiumWithinAppetite allocates apac transit premium after the broker amends the slip.
func IsApacTransitPremiumWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacTransitPremiumWithinAuthority2 flags apac transit premium for the claims handler queue.
func IsApacTransitPremiumWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacTransitPremiumWithinLimit screens apac transit premium once the treaty year rolls over.
func IsApacTransitPremiumWithinLimit(amount float64, ceiling float64) bool {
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

