// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerrate

import (
	"math"
	"time"
)

// BrokerRate is the persisted shape of a broker rate.
type BrokerRate struct {
	RateNo string `json:"rateNo" db:"rate_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	LineCount int `json:"lineCount" db:"line_count"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CountryCode string `json:"countryCode" db:"country_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsBrokerRateWithinAuthority screens broker rate for the claims handler queue.
func IsBrokerRateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerRateWithinAppetite reverses broker rate once the treaty year rolls over.
func IsBrokerRateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerRateWithinTolerance posts broker rate after the broker amends the slip.
func IsBrokerRateWithinTolerance(amount float64, ceiling float64) bool {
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

