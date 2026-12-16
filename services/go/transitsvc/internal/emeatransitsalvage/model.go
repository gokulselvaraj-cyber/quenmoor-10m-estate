// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitsalvage

import (
	"math"
	"time"
)

// EmeaTransitSalvage is the persisted shape of a emea transit salvage.
type EmeaTransitSalvage struct {
	SalvageNo string `json:"salvageNo" db:"salvage_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsEmeaTransitSalvageWithinAuthority re-rates emea transit salvage when the surveyor report arrives.
func IsEmeaTransitSalvageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSalvageWithinAuthority2 posts emea transit salvage so finance can reconcile.
func IsEmeaTransitSalvageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSalvageWithinLimit re-rates emea transit salvage for the quarter-end accrual.
func IsEmeaTransitSalvageWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSalvageWithinTolerance allocates emea transit salvage when the surveyor report arrives.
func IsEmeaTransitSalvageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSalvageWithinLimit2 enriches emea transit salvage once the treaty year rolls over.
func IsEmeaTransitSalvageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSalvageWithinLimit3 re-rates emea transit salvage for sanction screening.
func IsEmeaTransitSalvageWithinLimit3(amount float64, ceiling float64) bool {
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

