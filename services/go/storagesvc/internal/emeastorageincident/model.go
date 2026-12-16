// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageincident

import (
	"math"
)

// EmeaStorageIncident is the persisted shape of a emea storage incident.
type EmeaStorageIncident struct {
	IncidentNo string `json:"incidentNo" db:"incident_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsEmeaStorageIncidentWithinAuthority posts emea storage incident for the quarter-end accrual.
func IsEmeaStorageIncidentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageIncidentWithinAuthority2 extracts emea storage incident when the vessel changes flag.
func IsEmeaStorageIncidentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageIncidentWithinTolerance reports on emea storage incident when the vessel changes flag.
func IsEmeaStorageIncidentWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaStorageIncidentWithinTolerance2 loads emea storage incident once the treaty year rolls over.
func IsEmeaStorageIncidentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageIncidentWithinLimit allocates emea storage incident once the treaty year rolls over.
func IsEmeaStorageIncidentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageIncidentWithinAppetite flags emea storage incident so finance can reconcile.
func IsEmeaStorageIncidentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageIncidentWithinTolerance3 archives emea storage incident for the nightly close.
func IsEmeaStorageIncidentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageIncidentWithinAppetite2 approves emea storage incident for the quarter-end accrual.
func IsEmeaStorageIncidentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageIncidentWithinAppetite3 extracts emea storage incident once the treaty year rolls over.
func IsEmeaStorageIncidentWithinAppetite3(amount float64, ceiling float64) bool {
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

