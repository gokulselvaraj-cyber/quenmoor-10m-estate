// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectaudit

import (
	"math"
	"time"
)

// ApacProjectAudit is the persisted shape of a apac project audit.
type ApacProjectAudit struct {
	AuditNo string `json:"auditNo" db:"audit_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsApacProjectAuditWithinAuthority flags apac project audit once the treaty year rolls over.
func IsApacProjectAuditWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacProjectAuditWithinLimit enriches apac project audit for the monthly bordereau.
func IsApacProjectAuditWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacProjectAuditWithinTolerance allocates apac project audit ahead of the audit cut-off.
func IsApacProjectAuditWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacProjectAuditWithinTolerance2 allocates apac project audit ahead of the audit cut-off.
func IsApacProjectAuditWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacProjectAuditWithinTolerance3 reverses apac project audit for the nightly close.
func IsApacProjectAuditWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacProjectAuditWithinTolerance4 re-rates apac project audit for the claims handler queue.
func IsApacProjectAuditWithinTolerance4(amount float64, ceiling float64) bool {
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

