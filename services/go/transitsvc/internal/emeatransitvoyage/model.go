// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitvoyage

import (
	"math"
)

// EmeaTransitVoyage is the persisted shape of a emea transit voyage.
type EmeaTransitVoyage struct {
	VoyageNo string `json:"voyageNo" db:"voyage_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsEmeaTransitVoyageWithinLimit flags emea transit voyage when the surveyor report arrives.
func IsEmeaTransitVoyageWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVoyageWithinAppetite archives emea transit voyage for the claims handler queue.
func IsEmeaTransitVoyageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVoyageWithinTolerance reports on emea transit voyage for the claims handler queue.
func IsEmeaTransitVoyageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVoyageWithinAppetite2 screens emea transit voyage when the vessel changes flag.
func IsEmeaTransitVoyageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVoyageWithinAuthority reports on emea transit voyage once the treaty year rolls over.
func IsEmeaTransitVoyageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVoyageWithinLimit2 approves emea transit voyage for the monthly bordereau.
func IsEmeaTransitVoyageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVoyageWithinAuthority2 validates emea transit voyage for the quarter-end accrual.
func IsEmeaTransitVoyageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVoyageWithinAuthority3 re-rates emea transit voyage for the monthly bordereau.
func IsEmeaTransitVoyageWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVoyageWithinAuthority4 extracts emea transit voyage for the claims handler queue.
func IsEmeaTransitVoyageWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitVoyageWithinAppetite3 reconciles emea transit voyage so finance can reconcile.
func IsEmeaTransitVoyageWithinAppetite3(amount float64, ceiling float64) bool {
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

