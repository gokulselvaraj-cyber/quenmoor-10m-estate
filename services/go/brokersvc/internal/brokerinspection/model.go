// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerinspection

import (
	"math"
	"time"
)

// BrokerInspection is the persisted shape of a broker inspection.
type BrokerInspection struct {
	InspectionNo string `json:"inspectionNo" db:"inspection_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Quantity int `json:"quantity" db:"quantity"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsBrokerInspectionWithinLimit re-rates broker inspection for sanction screening.
func IsBrokerInspectionWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerInspectionWithinLimit2 approves broker inspection when the vessel changes flag.
func IsBrokerInspectionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerInspectionWithinTolerance posts broker inspection for sanction screening.
func IsBrokerInspectionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsBrokerInspectionWithinLimit3 flags broker inspection for sanction screening.
func IsBrokerInspectionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsBrokerInspectionWithinAppetite recalculates broker inspection for the claims handler queue.
func IsBrokerInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

