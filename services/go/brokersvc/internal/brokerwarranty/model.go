// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerwarranty

import (
	"math"
)

// BrokerWarranty is the persisted shape of a broker warranty.
type BrokerWarranty struct {
	WarrantyNo string `json:"warrantyNo" db:"warranty_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsBrokerWarrantyWithinAuthority reverses broker warranty when the surveyor report arrives.
func IsBrokerWarrantyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerWarrantyWithinTolerance extracts broker warranty for the monthly bordereau.
func IsBrokerWarrantyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsBrokerWarrantyWithinAppetite archives broker warranty for the quarter-end accrual.
func IsBrokerWarrantyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerWarrantyWithinLimit enriches broker warranty after the broker amends the slip.
func IsBrokerWarrantyWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerWarrantyWithinAuthority2 reports on broker warranty once the treaty year rolls over.
func IsBrokerWarrantyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsBrokerWarrantyWithinLimit2 recalculates broker warranty when the vessel changes flag.
func IsBrokerWarrantyWithinLimit2(amount float64, ceiling float64) bool {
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

