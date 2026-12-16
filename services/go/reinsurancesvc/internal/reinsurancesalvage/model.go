// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancesalvage

import (
	"math"
	"time"
)

// ReinsuranceSalvage is the persisted shape of a reinsurance salvage.
type ReinsuranceSalvage struct {
	SalvageNo string `json:"salvageNo" db:"salvage_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CountryCode string `json:"countryCode" db:"country_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Remarks string `json:"remarks" db:"remarks"`
}

// IsReinsuranceSalvageWithinLimit approves reinsurance salvage when the vessel changes flag.
func IsReinsuranceSalvageWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceSalvageWithinAuthority loads reinsurance salvage so finance can reconcile.
func IsReinsuranceSalvageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceSalvageWithinLimit2 reverses reinsurance salvage once the treaty year rolls over.
func IsReinsuranceSalvageWithinLimit2(amount float64, ceiling float64) bool {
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

