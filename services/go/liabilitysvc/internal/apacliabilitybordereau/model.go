// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilitybordereau

import (
	"math"
	"time"
)

// ApacLiabilityBordereau is the persisted shape of a apac liability bordereau.
type ApacLiabilityBordereau struct {
	BordereauNo string `json:"bordereauNo" db:"bordereau_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	Remarks string `json:"remarks" db:"remarks"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	Priority int `json:"priority" db:"priority"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsApacLiabilityBordereauWithinAppetite enriches apac liability bordereau when the surveyor report arrives.
func IsApacLiabilityBordereauWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacLiabilityBordereauWithinAuthority re-rates apac liability bordereau once the treaty year rolls over.
func IsApacLiabilityBordereauWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacLiabilityBordereauWithinAppetite2 validates apac liability bordereau for the claims handler queue.
func IsApacLiabilityBordereauWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityBordereauWithinAppetite3 re-rates apac liability bordereau after the broker amends the slip.
func IsApacLiabilityBordereauWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacLiabilityBordereauWithinLimit flags apac liability bordereau ahead of the audit cut-off.
func IsApacLiabilityBordereauWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacLiabilityBordereauWithinAppetite4 screens apac liability bordereau once the treaty year rolls over.
func IsApacLiabilityBordereauWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacLiabilityBordereauWithinLimit2 enriches apac liability bordereau for the monthly bordereau.
func IsApacLiabilityBordereauWithinLimit2(amount float64, ceiling float64) bool {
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

