// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokervoyage

import (
	"math"
	"time"
)

// EmeaBrokerVoyage is the persisted shape of a emea broker voyage.
type EmeaBrokerVoyage struct {
	VoyageNo string `json:"voyageNo" db:"voyage_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsEmeaBrokerVoyageWithinTolerance re-rates emea broker voyage for the nightly close.
func IsEmeaBrokerVoyageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerVoyageWithinAuthority validates emea broker voyage before it reaches the ledger.
func IsEmeaBrokerVoyageWithinAuthority(amount float64, ceiling float64) bool {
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

