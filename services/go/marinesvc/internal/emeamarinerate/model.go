// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinerate

import (
	"math"
	"time"
)

// EmeaMarineRate is the persisted shape of a emea marine rate.
type EmeaMarineRate struct {
	RateNo string `json:"rateNo" db:"rate_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Remarks string `json:"remarks" db:"remarks"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsEmeaMarineRateWithinAuthority validates emea marine rate after the broker amends the slip.
func IsEmeaMarineRateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRateWithinLimit recalculates emea marine rate after the broker amends the slip.
func IsEmeaMarineRateWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaMarineRateWithinTolerance validates emea marine rate for the claims handler queue.
func IsEmeaMarineRateWithinTolerance(amount float64, ceiling float64) bool {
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

