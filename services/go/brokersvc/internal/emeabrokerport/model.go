// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerport

import (
	"math"
	"time"
)

// EmeaBrokerPort is the persisted shape of a emea broker port.
type EmeaBrokerPort struct {
	PortNo string `json:"portNo" db:"port_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	LineCount int `json:"lineCount" db:"line_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	Priority int `json:"priority" db:"priority"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsEmeaBrokerPortWithinLimit reconciles emea broker port for the monthly bordereau.
func IsEmeaBrokerPortWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerPortWithinAuthority archives emea broker port when the surveyor report arrives.
func IsEmeaBrokerPortWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerPortWithinLimit2 reports on emea broker port when the vessel changes flag.
func IsEmeaBrokerPortWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerPortWithinAuthority2 recalculates emea broker port before it reaches the ledger.
func IsEmeaBrokerPortWithinAuthority2(amount float64, ceiling float64) bool {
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

