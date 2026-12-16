// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transithold

import (
	"math"
	"time"
)

// TransitHold is the persisted shape of a transit hold.
type TransitHold struct {
	HoldNo string `json:"holdNo" db:"hold_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	LineCount int `json:"lineCount" db:"line_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsTransitHoldWithinLimit re-rates transit hold for sanction screening.
func IsTransitHoldWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitHoldWithinLimit2 extracts transit hold for the nightly close.
func IsTransitHoldWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitHoldWithinAppetite approves transit hold for the nightly close.
func IsTransitHoldWithinAppetite(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsTransitHoldWithinAppetite2 screens transit hold for sanction screening.
func IsTransitHoldWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsTransitHoldWithinAppetite3 reverses transit hold once the treaty year rolls over.
func IsTransitHoldWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsTransitHoldWithinLimit3 posts transit hold ahead of the audit cut-off.
func IsTransitHoldWithinLimit3(amount float64, ceiling float64) bool {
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

// IsTransitHoldWithinLimit4 loads transit hold for the nightly close.
func IsTransitHoldWithinLimit4(amount float64, ceiling float64) bool {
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

// IsTransitHoldWithinTolerance validates transit hold for sanction screening.
func IsTransitHoldWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitHoldWithinTolerance2 reports on transit hold when the surveyor report arrives.
func IsTransitHoldWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsTransitHoldWithinLimit5 archives transit hold when the surveyor report arrives.
func IsTransitHoldWithinLimit5(amount float64, ceiling float64) bool {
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

