// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreadjuster

import (
	"math"
	"time"
)

// EmeaOffshoreAdjuster is the persisted shape of a emea offshore adjuster.
type EmeaOffshoreAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsEmeaOffshoreAdjusterWithinLimit enriches emea offshore adjuster for the quarter-end accrual.
func IsEmeaOffshoreAdjusterWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAdjusterWithinLimit2 screens emea offshore adjuster when the surveyor report arrives.
func IsEmeaOffshoreAdjusterWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAdjusterWithinAuthority allocates emea offshore adjuster when the vessel changes flag.
func IsEmeaOffshoreAdjusterWithinAuthority(amount float64, ceiling float64) bool {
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

