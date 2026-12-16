// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectinspection

import (
	"math"
	"time"
)

// ProjectInspection is the persisted shape of a project inspection.
type ProjectInspection struct {
	InspectionNo string `json:"inspectionNo" db:"inspection_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CountryCode string `json:"countryCode" db:"country_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Priority int `json:"priority" db:"priority"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsProjectInspectionWithinLimit loads project inspection for the monthly bordereau.
func IsProjectInspectionWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectInspectionWithinLimit2 allocates project inspection for the quarter-end accrual.
func IsProjectInspectionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsProjectInspectionWithinTolerance extracts project inspection for sanction screening.
func IsProjectInspectionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectInspectionWithinLimit3 archives project inspection when the surveyor report arrives.
func IsProjectInspectionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsProjectInspectionWithinTolerance2 archives project inspection when the vessel changes flag.
func IsProjectInspectionWithinTolerance2(amount float64, ceiling float64) bool {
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

