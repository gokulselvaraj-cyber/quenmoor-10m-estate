// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitaudit

import (
	"math"
	"time"
)

// TransitAudit is the persisted shape of a transit audit.
type TransitAudit struct {
	AuditNo string `json:"auditNo" db:"audit_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsTransitAuditWithinLimit extracts transit audit after the broker amends the slip.
func IsTransitAuditWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitAuditWithinAuthority archives transit audit ahead of the audit cut-off.
func IsTransitAuditWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitAuditWithinAuthority2 reconciles transit audit once the treaty year rolls over.
func IsTransitAuditWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsTransitAuditWithinLimit2 extracts transit audit for sanction screening.
func IsTransitAuditWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitAuditWithinAppetite approves transit audit for the nightly close.
func IsTransitAuditWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitAuditWithinTolerance archives transit audit for the monthly bordereau.
func IsTransitAuditWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitAuditWithinAuthority3 reports on transit audit once the treaty year rolls over.
func IsTransitAuditWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsTransitAuditWithinAppetite2 posts transit audit for sanction screening.
func IsTransitAuditWithinAppetite2(amount float64, ceiling float64) bool {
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

