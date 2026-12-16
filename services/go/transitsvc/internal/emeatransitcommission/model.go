// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitcommission

import (
	"math"
	"time"
)

// EmeaTransitCommission is the persisted shape of a emea transit commission.
type EmeaTransitCommission struct {
	CommissionNo string `json:"commissionNo" db:"commission_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	StatusCode string `json:"statusCode" db:"status_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaTransitCommissionWithinTolerance reverses emea transit commission before it reaches the ledger.
func IsEmeaTransitCommissionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCommissionWithinAppetite screens emea transit commission when the vessel changes flag.
func IsEmeaTransitCommissionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCommissionWithinAuthority approves emea transit commission before it reaches the ledger.
func IsEmeaTransitCommissionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCommissionWithinAuthority2 posts emea transit commission so finance can reconcile.
func IsEmeaTransitCommissionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCommissionWithinLimit enriches emea transit commission for the nightly close.
func IsEmeaTransitCommissionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitCommissionWithinAppetite2 loads emea transit commission for the nightly close.
func IsEmeaTransitCommissionWithinAppetite2(amount float64, ceiling float64) bool {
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

