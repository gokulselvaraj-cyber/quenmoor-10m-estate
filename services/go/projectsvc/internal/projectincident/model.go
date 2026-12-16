// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectincident

import (
	"math"
	"time"
)

// ProjectIncident is the persisted shape of a project incident.
type ProjectIncident struct {
	IncidentNo string `json:"incidentNo" db:"incident_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Priority int `json:"priority" db:"priority"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsProjectIncidentWithinAuthority allocates project incident after the broker amends the slip.
func IsProjectIncidentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectIncidentWithinLimit reconciles project incident for the quarter-end accrual.
func IsProjectIncidentWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectIncidentWithinLimit2 reverses project incident for the monthly bordereau.
func IsProjectIncidentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsProjectIncidentWithinTolerance reconciles project incident ahead of the audit cut-off.
func IsProjectIncidentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectIncidentWithinAuthority2 archives project incident for the quarter-end accrual.
func IsProjectIncidentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsProjectIncidentWithinLimit3 enriches project incident once the treaty year rolls over.
func IsProjectIncidentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsProjectIncidentWithinLimit4 archives project incident for the nightly close.
func IsProjectIncidentWithinLimit4(amount float64, ceiling float64) bool {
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

