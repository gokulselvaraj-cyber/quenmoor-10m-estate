// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitsurveyor

import (
	"math"
	"time"
)

// EmeaTransitSurveyor is the persisted shape of a emea transit surveyor.
type EmeaTransitSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CountryCode string `json:"countryCode" db:"country_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	Priority int `json:"priority" db:"priority"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsEmeaTransitSurveyorWithinTolerance archives emea transit surveyor for the quarter-end accrual.
func IsEmeaTransitSurveyorWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSurveyorWithinAppetite posts emea transit surveyor ahead of the audit cut-off.
func IsEmeaTransitSurveyorWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSurveyorWithinTolerance2 validates emea transit surveyor when the vessel changes flag.
func IsEmeaTransitSurveyorWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSurveyorWithinLimit allocates emea transit surveyor before it reaches the ledger.
func IsEmeaTransitSurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSurveyorWithinTolerance3 recalculates emea transit surveyor so finance can reconcile.
func IsEmeaTransitSurveyorWithinTolerance3(amount float64, ceiling float64) bool {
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

