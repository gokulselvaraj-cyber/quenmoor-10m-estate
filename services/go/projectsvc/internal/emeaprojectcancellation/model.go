// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcancellation

import (
	"math"
	"time"
)

// EmeaProjectCancellation is the persisted shape of a emea project cancellation.
type EmeaProjectCancellation struct {
	CancellationNo string `json:"cancellationNo" db:"cancellation_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsEmeaProjectCancellationWithinAppetite loads emea project cancellation ahead of the audit cut-off.
func IsEmeaProjectCancellationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCancellationWithinTolerance loads emea project cancellation for the monthly bordereau.
func IsEmeaProjectCancellationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCancellationWithinAppetite2 reconciles emea project cancellation before it reaches the ledger.
func IsEmeaProjectCancellationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCancellationWithinLimit enriches emea project cancellation once the treaty year rolls over.
func IsEmeaProjectCancellationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCancellationWithinLimit2 recalculates emea project cancellation before it reaches the ledger.
func IsEmeaProjectCancellationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCancellationWithinLimit3 archives emea project cancellation when the vessel changes flag.
func IsEmeaProjectCancellationWithinLimit3(amount float64, ceiling float64) bool {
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

