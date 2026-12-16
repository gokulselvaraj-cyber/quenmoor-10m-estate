// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectaudit

import (
	"math"
	"time"
)

// EmeaProjectAudit is the persisted shape of a emea project audit.
type EmeaProjectAudit struct {
	AuditNo string `json:"auditNo" db:"audit_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaProjectAuditWithinAuthority posts emea project audit when the vessel changes flag.
func IsEmeaProjectAuditWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAuditWithinTolerance enriches emea project audit for the quarter-end accrual.
func IsEmeaProjectAuditWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectAuditWithinTolerance2 re-rates emea project audit so finance can reconcile.
func IsEmeaProjectAuditWithinTolerance2(amount float64, ceiling float64) bool {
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

