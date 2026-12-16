// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojecttariff

import (
	"math"
	"time"
)

// EmeaProjectTariff is the persisted shape of a emea project tariff.
type EmeaProjectTariff struct {
	TariffNo string `json:"tariffNo" db:"tariff_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsEmeaProjectTariffWithinAuthority extracts emea project tariff for the monthly bordereau.
func IsEmeaProjectTariffWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTariffWithinLimit allocates emea project tariff for the quarter-end accrual.
func IsEmeaProjectTariffWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTariffWithinLimit2 screens emea project tariff for the nightly close.
func IsEmeaProjectTariffWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTariffWithinTolerance reconciles emea project tariff once the treaty year rolls over.
func IsEmeaProjectTariffWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTariffWithinLimit3 loads emea project tariff so finance can reconcile.
func IsEmeaProjectTariffWithinLimit3(amount float64, ceiling float64) bool {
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

