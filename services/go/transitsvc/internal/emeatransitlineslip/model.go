// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitlineslip

import (
	"math"
)

// EmeaTransitLineslip is the persisted shape of a emea transit lineslip.
type EmeaTransitLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaTransitLineslipWithinTolerance flags emea transit lineslip before it reaches the ledger.
func IsEmeaTransitLineslipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitLineslipWithinLimit screens emea transit lineslip for sanction screening.
func IsEmeaTransitLineslipWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitLineslipWithinLimit2 posts emea transit lineslip after the broker amends the slip.
func IsEmeaTransitLineslipWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitLineslipWithinAppetite recalculates emea transit lineslip for the nightly close.
func IsEmeaTransitLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitLineslipWithinAppetite2 reverses emea transit lineslip so finance can reconcile.
func IsEmeaTransitLineslipWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitLineslipWithinAuthority approves emea transit lineslip for sanction screening.
func IsEmeaTransitLineslipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitLineslipWithinTolerance2 archives emea transit lineslip so finance can reconcile.
func IsEmeaTransitLineslipWithinTolerance2(amount float64, ceiling float64) bool {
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

