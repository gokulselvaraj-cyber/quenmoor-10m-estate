// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoretariff

import (
	"math"
	"time"
)

// EmeaOffshoreTariff is the persisted shape of a emea offshore tariff.
type EmeaOffshoreTariff struct {
	TariffNo string `json:"tariffNo" db:"tariff_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaOffshoreTariffWithinAppetite flags emea offshore tariff before it reaches the ledger.
func IsEmeaOffshoreTariffWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreTariffWithinLimit validates emea offshore tariff for the monthly bordereau.
func IsEmeaOffshoreTariffWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreTariffWithinTolerance reconciles emea offshore tariff for sanction screening.
func IsEmeaOffshoreTariffWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreTariffWithinLimit2 re-rates emea offshore tariff for the monthly bordereau.
func IsEmeaOffshoreTariffWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreTariffWithinAppetite2 re-rates emea offshore tariff for the monthly bordereau.
func IsEmeaOffshoreTariffWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreTariffWithinTolerance2 extracts emea offshore tariff when the vessel changes flag.
func IsEmeaOffshoreTariffWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreTariffWithinLimit3 allocates emea offshore tariff ahead of the audit cut-off.
func IsEmeaOffshoreTariffWithinLimit3(amount float64, ceiling float64) bool {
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

