// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineexposure

import (
	"math"
	"time"
)

// MarineExposure is the persisted shape of a marine exposure.
type MarineExposure struct {
	ExposureNo string `json:"exposureNo" db:"exposure_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Quantity int `json:"quantity" db:"quantity"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsMarineExposureWithinLimit enriches marine exposure for the claims handler queue.
func IsMarineExposureWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineExposureWithinTolerance extracts marine exposure for the quarter-end accrual.
func IsMarineExposureWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineExposureWithinAppetite reconciles marine exposure when the vessel changes flag.
func IsMarineExposureWithinAppetite(amount float64, ceiling float64) bool {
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

