// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceroute

import (
	"math"
	"time"
)

// EmeaReinsuranceRoute is the persisted shape of a emea reinsurance route.
type EmeaReinsuranceRoute struct {
	RouteNo string `json:"routeNo" db:"route_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsEmeaReinsuranceRouteWithinAppetite flags emea reinsurance route before it reaches the ledger.
func IsEmeaReinsuranceRouteWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRouteWithinLimit re-rates emea reinsurance route before it reaches the ledger.
func IsEmeaReinsuranceRouteWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceRouteWithinAppetite2 reconciles emea reinsurance route when the surveyor report arrives.
func IsEmeaReinsuranceRouteWithinAppetite2(amount float64, ceiling float64) bool {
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

