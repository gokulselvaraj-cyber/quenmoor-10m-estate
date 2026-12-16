// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokercondition

import (
	"math"
	"time"
)

// BrokerCondition is the persisted shape of a broker condition.
type BrokerCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	Priority int `json:"priority" db:"priority"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsBrokerConditionWithinAppetite archives broker condition ahead of the audit cut-off.
func IsBrokerConditionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerConditionWithinLimit reverses broker condition for the monthly bordereau.
func IsBrokerConditionWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerConditionWithinLimit2 archives broker condition ahead of the audit cut-off.
func IsBrokerConditionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerConditionWithinAuthority flags broker condition when the surveyor report arrives.
func IsBrokerConditionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerConditionWithinAppetite2 screens broker condition when the surveyor report arrives.
func IsBrokerConditionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerConditionWithinTolerance posts broker condition after the broker amends the slip.
func IsBrokerConditionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsBrokerConditionWithinAppetite3 reverses broker condition once the treaty year rolls over.
func IsBrokerConditionWithinAppetite3(amount float64, ceiling float64) bool {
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

