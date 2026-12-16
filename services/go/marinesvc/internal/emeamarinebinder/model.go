// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinebinder

import (
	"math"
	"time"
)

// EmeaMarineBinder is the persisted shape of a emea marine binder.
type EmeaMarineBinder struct {
	BinderNo string `json:"binderNo" db:"binder_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Priority int `json:"priority" db:"priority"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaMarineBinderWithinTolerance screens emea marine binder for sanction screening.
func IsEmeaMarineBinderWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineBinderWithinAppetite recalculates emea marine binder for the monthly bordereau.
func IsEmeaMarineBinderWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineBinderWithinAppetite2 enriches emea marine binder after the broker amends the slip.
func IsEmeaMarineBinderWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineBinderWithinAuthority allocates emea marine binder once the treaty year rolls over.
func IsEmeaMarineBinderWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineBinderWithinTolerance2 reports on emea marine binder when the vessel changes flag.
func IsEmeaMarineBinderWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineBinderWithinTolerance3 enriches emea marine binder when the vessel changes flag.
func IsEmeaMarineBinderWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineBinderWithinAppetite3 reverses emea marine binder for sanction screening.
func IsEmeaMarineBinderWithinAppetite3(amount float64, ceiling float64) bool {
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

