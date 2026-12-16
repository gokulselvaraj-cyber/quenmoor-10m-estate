// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerreserve

import (
	"math"
	"time"
)

// EmeaBrokerReserve is the persisted shape of a emea broker reserve.
type EmeaBrokerReserve struct {
	ReserveNo string `json:"reserveNo" db:"reserve_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Priority int `json:"priority" db:"priority"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsEmeaBrokerReserveWithinTolerance recalculates emea broker reserve for the nightly close.
func IsEmeaBrokerReserveWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerReserveWithinLimit validates emea broker reserve once the treaty year rolls over.
func IsEmeaBrokerReserveWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerReserveWithinAuthority enriches emea broker reserve after the broker amends the slip.
func IsEmeaBrokerReserveWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerReserveWithinTolerance2 flags emea broker reserve once the treaty year rolls over.
func IsEmeaBrokerReserveWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerReserveWithinAuthority2 enriches emea broker reserve for the nightly close.
func IsEmeaBrokerReserveWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerReserveWithinAppetite re-rates emea broker reserve when the vessel changes flag.
func IsEmeaBrokerReserveWithinAppetite(amount float64, ceiling float64) bool {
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

