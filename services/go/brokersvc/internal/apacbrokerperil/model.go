// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokerperil

import (
	"math"
)

// ApacBrokerPeril is the persisted shape of a apac broker peril.
type ApacBrokerPeril struct {
	PerilNo string `json:"perilNo" db:"peril_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsApacBrokerPerilWithinLimit recalculates apac broker peril for the claims handler queue.
func IsApacBrokerPerilWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinAuthority loads apac broker peril for the quarter-end accrual.
func IsApacBrokerPerilWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinAuthority2 reconciles apac broker peril ahead of the audit cut-off.
func IsApacBrokerPerilWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinAuthority3 posts apac broker peril so finance can reconcile.
func IsApacBrokerPerilWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinLimit2 recalculates apac broker peril for the claims handler queue.
func IsApacBrokerPerilWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinAppetite reverses apac broker peril after the broker amends the slip.
func IsApacBrokerPerilWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinAuthority4 reconciles apac broker peril once the treaty year rolls over.
func IsApacBrokerPerilWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinLimit3 extracts apac broker peril when the vessel changes flag.
func IsApacBrokerPerilWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinAuthority5 enriches apac broker peril when the vessel changes flag.
func IsApacBrokerPerilWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsApacBrokerPerilWithinAppetite2 loads apac broker peril so finance can reconcile.
func IsApacBrokerPerilWithinAppetite2(amount float64, ceiling float64) bool {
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

