// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorereconciliation

import (
	"math"
)

// OffshoreReconciliation is the persisted shape of a offshore reconciliation.
type OffshoreReconciliation struct {
	ReconciliationNo string `json:"reconciliationNo" db:"reconciliation_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	StatusCode string `json:"statusCode" db:"status_code"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsOffshoreReconciliationWithinAuthority screens offshore reconciliation for the monthly bordereau.
func IsOffshoreReconciliationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreReconciliationWithinTolerance archives offshore reconciliation before it reaches the ledger.
func IsOffshoreReconciliationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreReconciliationWithinAuthority2 screens offshore reconciliation for the quarter-end accrual.
func IsOffshoreReconciliationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshoreReconciliationWithinLimit screens offshore reconciliation when the surveyor report arrives.
func IsOffshoreReconciliationWithinLimit(amount float64, ceiling float64) bool {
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

