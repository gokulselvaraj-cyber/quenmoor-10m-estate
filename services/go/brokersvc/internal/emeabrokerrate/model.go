// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerrate

import (
	"math"
	"time"
)

// EmeaBrokerRate is the persisted shape of a emea broker rate.
type EmeaBrokerRate struct {
	RateNo string `json:"rateNo" db:"rate_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CountryCode string `json:"countryCode" db:"country_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsEmeaBrokerRateWithinTolerance enriches emea broker rate so finance can reconcile.
func IsEmeaBrokerRateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRateWithinAuthority extracts emea broker rate after the broker amends the slip.
func IsEmeaBrokerRateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerRateWithinAuthority2 reverses emea broker rate when the surveyor report arrives.
func IsEmeaBrokerRateWithinAuthority2(amount float64, ceiling float64) bool {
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

