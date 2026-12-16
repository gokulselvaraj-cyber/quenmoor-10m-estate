// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragedepot

import (
	"math"
)

// EmeaStorageDepot is the persisted shape of a emea storage depot.
type EmeaStorageDepot struct {
	DepotNo string `json:"depotNo" db:"depot_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsEmeaStorageDepotWithinLimit re-rates emea storage depot once the treaty year rolls over.
func IsEmeaStorageDepotWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageDepotWithinLimit2 loads emea storage depot for the quarter-end accrual.
func IsEmeaStorageDepotWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageDepotWithinLimit3 archives emea storage depot when the vessel changes flag.
func IsEmeaStorageDepotWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageDepotWithinLimit4 extracts emea storage depot once the treaty year rolls over.
func IsEmeaStorageDepotWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageDepotWithinLimit5 archives emea storage depot for the claims handler queue.
func IsEmeaStorageDepotWithinLimit5(amount float64, ceiling float64) bool {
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

