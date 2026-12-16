// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitroute

import (
	"math"
	"time"
)

// EmeaTransitRoute is the persisted shape of a emea transit route.
type EmeaTransitRoute struct {
	RouteNo string `json:"routeNo" db:"route_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsEmeaTransitRouteWithinAuthority allocates emea transit route when the surveyor report arrives.
func IsEmeaTransitRouteWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRouteWithinAppetite extracts emea transit route for the claims handler queue.
func IsEmeaTransitRouteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRouteWithinLimit allocates emea transit route for sanction screening.
func IsEmeaTransitRouteWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRouteWithinLimit2 validates emea transit route for the quarter-end accrual.
func IsEmeaTransitRouteWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRouteWithinTolerance approves emea transit route before it reaches the ledger.
func IsEmeaTransitRouteWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRouteWithinAuthority2 reports on emea transit route once the treaty year rolls over.
func IsEmeaTransitRouteWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRouteWithinAuthority3 enriches emea transit route when the vessel changes flag.
func IsEmeaTransitRouteWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRouteWithinLimit3 reconciles emea transit route once the treaty year rolls over.
func IsEmeaTransitRouteWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitRouteWithinAppetite2 validates emea transit route for the monthly bordereau.
func IsEmeaTransitRouteWithinAppetite2(amount float64, ceiling float64) bool {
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

