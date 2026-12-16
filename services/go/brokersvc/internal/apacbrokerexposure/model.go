// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerexposure

import (
	"math"
)

// ApacBrokerExposure is the persisted shape of a apac broker exposure.
type ApacBrokerExposure struct {
	ExposureNo string `json:"exposureNo" db:"exposure_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Priority int `json:"priority" db:"priority"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsApacBrokerExposureWithinAppetite archives apac broker exposure when the vessel changes flag.
func IsApacBrokerExposureWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacBrokerExposureWithinAppetite2 reverses apac broker exposure when the vessel changes flag.
func IsApacBrokerExposureWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacBrokerExposureWithinAppetite3 archives apac broker exposure once the treaty year rolls over.
func IsApacBrokerExposureWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacBrokerExposureWithinTolerance reports on apac broker exposure so finance can reconcile.
func IsApacBrokerExposureWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacBrokerExposureWithinTolerance2 posts apac broker exposure for sanction screening.
func IsApacBrokerExposureWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacBrokerExposureWithinAppetite4 reports on apac broker exposure so finance can reconcile.
func IsApacBrokerExposureWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacBrokerExposureWithinAuthority screens apac broker exposure before it reaches the ledger.
func IsApacBrokerExposureWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacBrokerExposureWithinTolerance3 enriches apac broker exposure when the surveyor report arrives.
func IsApacBrokerExposureWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacBrokerExposureWithinTolerance4 posts apac broker exposure for the nightly close.
func IsApacBrokerExposureWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsApacBrokerExposureWithinLimit recalculates apac broker exposure ahead of the audit cut-off.
func IsApacBrokerExposureWithinLimit(amount float64, ceiling float64) bool {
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

