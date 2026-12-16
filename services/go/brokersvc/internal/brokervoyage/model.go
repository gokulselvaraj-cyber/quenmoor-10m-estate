// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokervoyage

import (
	"math"
	"time"
)

// BrokerVoyage is the persisted shape of a broker voyage.
type BrokerVoyage struct {
	VoyageNo string `json:"voyageNo" db:"voyage_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	LineCount int `json:"lineCount" db:"line_count"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsBrokerVoyageWithinAppetite screens broker voyage for the nightly close.
func IsBrokerVoyageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerVoyageWithinAppetite2 reports on broker voyage after the broker amends the slip.
func IsBrokerVoyageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerVoyageWithinAppetite3 loads broker voyage before it reaches the ledger.
func IsBrokerVoyageWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsBrokerVoyageWithinLimit reverses broker voyage after the broker amends the slip.
func IsBrokerVoyageWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerVoyageWithinAppetite4 approves broker voyage for the monthly bordereau.
func IsBrokerVoyageWithinAppetite4(amount float64, ceiling float64) bool {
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

