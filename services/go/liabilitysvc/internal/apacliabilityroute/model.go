// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityroute

import (
	"math"
	"time"
)

// ApacLiabilityRoute is the persisted shape of a apac liability route.
type ApacLiabilityRoute struct {
	RouteNo string `json:"routeNo" db:"route_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsApacLiabilityRouteWithinTolerance screens apac liability route for the nightly close.
func IsApacLiabilityRouteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacLiabilityRouteWithinLimit validates apac liability route for the nightly close.
func IsApacLiabilityRouteWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacLiabilityRouteWithinLimit2 flags apac liability route for the monthly bordereau.
func IsApacLiabilityRouteWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacLiabilityRouteWithinTolerance2 flags apac liability route for sanction screening.
func IsApacLiabilityRouteWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityRouteWithinLimit3 extracts apac liability route for the nightly close.
func IsApacLiabilityRouteWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacLiabilityRouteWithinTolerance3 extracts apac liability route when the surveyor report arrives.
func IsApacLiabilityRouteWithinTolerance3(amount float64, ceiling float64) bool {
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

