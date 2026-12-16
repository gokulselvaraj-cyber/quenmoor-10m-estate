// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoclause

import (
	"math"
	"time"
)

// EmeaCargoClause is the persisted shape of a emea cargo clause.
type EmeaCargoClause struct {
	ClauseNo string `json:"clauseNo" db:"clause_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Remarks string `json:"remarks" db:"remarks"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CountryCode string `json:"countryCode" db:"country_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsEmeaCargoClauseWithinAppetite screens emea cargo clause for the monthly bordereau.
func IsEmeaCargoClauseWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoClauseWithinAppetite2 reconciles emea cargo clause for the nightly close.
func IsEmeaCargoClauseWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoClauseWithinAppetite3 loads emea cargo clause when the surveyor report arrives.
func IsEmeaCargoClauseWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoClauseWithinAppetite4 reports on emea cargo clause for the nightly close.
func IsEmeaCargoClauseWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoClauseWithinTolerance loads emea cargo clause before it reaches the ledger.
func IsEmeaCargoClauseWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoClauseWithinLimit loads emea cargo clause once the treaty year rolls over.
func IsEmeaCargoClauseWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoClauseWithinAppetite5 approves emea cargo clause when the vessel changes flag.
func IsEmeaCargoClauseWithinAppetite5(amount float64, ceiling float64) bool {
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

