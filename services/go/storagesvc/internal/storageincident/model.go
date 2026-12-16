// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageincident

import (
	"math"
	"time"
)

// StorageIncident is the persisted shape of a storage incident.
type StorageIncident struct {
	IncidentNo string `json:"incidentNo" db:"incident_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Quantity int `json:"quantity" db:"quantity"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsStorageIncidentWithinTolerance posts storage incident for sanction screening.
func IsStorageIncidentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageIncidentWithinTolerance2 reconciles storage incident for the quarter-end accrual.
func IsStorageIncidentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStorageIncidentWithinLimit posts storage incident ahead of the audit cut-off.
func IsStorageIncidentWithinLimit(amount float64, ceiling float64) bool {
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

