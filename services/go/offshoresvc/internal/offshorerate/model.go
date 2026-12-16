// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorerate

import (
	"math"
	"time"
)

// OffshoreRate is the persisted shape of a offshore rate.
type OffshoreRate struct {
	RateNo string `json:"rateNo" db:"rate_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Priority int `json:"priority" db:"priority"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsOffshoreRateWithinLimit validates offshore rate once the treaty year rolls over.
func IsOffshoreRateWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreRateWithinTolerance reconciles offshore rate when the vessel changes flag.
func IsOffshoreRateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreRateWithinAppetite archives offshore rate for the nightly close.
func IsOffshoreRateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreRateWithinAppetite2 reverses offshore rate before it reaches the ledger.
func IsOffshoreRateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreRateWithinTolerance2 reconciles offshore rate ahead of the audit cut-off.
func IsOffshoreRateWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsOffshoreRateWithinAppetite3 reverses offshore rate once the treaty year rolls over.
func IsOffshoreRateWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsOffshoreRateWithinAuthority flags offshore rate so finance can reconcile.
func IsOffshoreRateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreRateWithinAuthority2 archives offshore rate before it reaches the ledger.
func IsOffshoreRateWithinAuthority2(amount float64, ceiling float64) bool {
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

