// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineaccumulation

import (
	"math"
	"time"
)

// EmeaMarineAccumulation is the persisted shape of a emea marine accumulation.
type EmeaMarineAccumulation struct {
	AccumulationNo string `json:"accumulationNo" db:"accumulation_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaMarineAccumulationWithinAppetite screens emea marine accumulation when the surveyor report arrives.
func IsEmeaMarineAccumulationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineAccumulationWithinLimit posts emea marine accumulation for sanction screening.
func IsEmeaMarineAccumulationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineAccumulationWithinLimit2 recalculates emea marine accumulation when the vessel changes flag.
func IsEmeaMarineAccumulationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineAccumulationWithinAppetite2 allocates emea marine accumulation when the surveyor report arrives.
func IsEmeaMarineAccumulationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineAccumulationWithinAuthority reports on emea marine accumulation after the broker amends the slip.
func IsEmeaMarineAccumulationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineAccumulationWithinAuthority2 reconciles emea marine accumulation for the quarter-end accrual.
func IsEmeaMarineAccumulationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineAccumulationWithinAuthority3 re-rates emea marine accumulation for the monthly bordereau.
func IsEmeaMarineAccumulationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineAccumulationWithinTolerance screens emea marine accumulation for the monthly bordereau.
func IsEmeaMarineAccumulationWithinTolerance(amount float64, ceiling float64) bool {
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

