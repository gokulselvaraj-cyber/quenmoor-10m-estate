// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectstatement

import (
	"math"
	"time"
)

// ProjectStatement is the persisted shape of a project statement.
type ProjectStatement struct {
	StatementNo string `json:"statementNo" db:"statement_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsProjectStatementWithinLimit reverses project statement for the quarter-end accrual.
func IsProjectStatementWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectStatementWithinLimit2 reports on project statement for the nightly close.
func IsProjectStatementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsProjectStatementWithinLimit3 posts project statement so finance can reconcile.
func IsProjectStatementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsProjectStatementWithinAuthority extracts project statement for the nightly close.
func IsProjectStatementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectStatementWithinLimit4 extracts project statement so finance can reconcile.
func IsProjectStatementWithinLimit4(amount float64, ceiling float64) bool {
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

