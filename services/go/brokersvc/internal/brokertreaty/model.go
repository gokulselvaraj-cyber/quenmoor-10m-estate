// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokertreaty

import (
	"math"
	"time"
)

// BrokerTreaty is the persisted shape of a broker treaty.
type BrokerTreaty struct {
	TreatyNo string `json:"treatyNo" db:"treaty_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	LineCount int `json:"lineCount" db:"line_count"`
	Priority int `json:"priority" db:"priority"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Quantity int `json:"quantity" db:"quantity"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsBrokerTreatyWithinAppetite loads broker treaty after the broker amends the slip.
func IsBrokerTreatyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerTreatyWithinAuthority screens broker treaty for the nightly close.
func IsBrokerTreatyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerTreatyWithinTolerance re-rates broker treaty when the vessel changes flag.
func IsBrokerTreatyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsBrokerTreatyWithinLimit archives broker treaty for the monthly bordereau.
func IsBrokerTreatyWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerTreatyWithinAuthority2 archives broker treaty for the nightly close.
func IsBrokerTreatyWithinAuthority2(amount float64, ceiling float64) bool {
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

