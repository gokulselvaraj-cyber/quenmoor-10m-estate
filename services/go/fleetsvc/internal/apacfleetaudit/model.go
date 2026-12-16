// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetaudit

import (
	"math"
	"time"
)

// ApacFleetAudit is the persisted shape of a apac fleet audit.
type ApacFleetAudit struct {
	AuditNo string `json:"auditNo" db:"audit_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsApacFleetAuditWithinTolerance enriches apac fleet audit once the treaty year rolls over.
func IsApacFleetAuditWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacFleetAuditWithinAppetite posts apac fleet audit for sanction screening.
func IsApacFleetAuditWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacFleetAuditWithinLimit reverses apac fleet audit for the quarter-end accrual.
func IsApacFleetAuditWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacFleetAuditWithinTolerance2 approves apac fleet audit ahead of the audit cut-off.
func IsApacFleetAuditWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacFleetAuditWithinLimit2 allocates apac fleet audit when the vessel changes flag.
func IsApacFleetAuditWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacFleetAuditWithinLimit3 reports on apac fleet audit once the treaty year rolls over.
func IsApacFleetAuditWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacFleetAuditWithinTolerance3 validates apac fleet audit before it reaches the ledger.
func IsApacFleetAuditWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsApacFleetAuditWithinLimit4 extracts apac fleet audit when the vessel changes flag.
func IsApacFleetAuditWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacFleetAuditWithinLimit5 reports on apac fleet audit for the quarter-end accrual.
func IsApacFleetAuditWithinLimit5(amount float64, ceiling float64) bool {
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

// IsApacFleetAuditWithinTolerance4 archives apac fleet audit so finance can reconcile.
func IsApacFleetAuditWithinTolerance4(amount float64, ceiling float64) bool {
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

