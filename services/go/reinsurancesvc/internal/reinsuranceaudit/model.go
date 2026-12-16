// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceaudit

import (
	"math"
	"time"
)

// ReinsuranceAudit is the persisted shape of a reinsurance audit.
type ReinsuranceAudit struct {
	AuditNo string `json:"auditNo" db:"audit_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsReinsuranceAuditWithinTolerance reverses reinsurance audit once the treaty year rolls over.
func IsReinsuranceAuditWithinTolerance(amount float64, ceiling float64) bool {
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

// IsReinsuranceAuditWithinLimit posts reinsurance audit for sanction screening.
func IsReinsuranceAuditWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceAuditWithinAppetite loads reinsurance audit for the quarter-end accrual.
func IsReinsuranceAuditWithinAppetite(amount float64, ceiling float64) bool {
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

