// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerbordereau

import (
	"math"
	"time"
)

// BrokerBordereau is the persisted shape of a broker bordereau.
type BrokerBordereau struct {
	BordereauNo string `json:"bordereauNo" db:"bordereau_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Priority int `json:"priority" db:"priority"`
}

// IsBrokerBordereauWithinAppetite reports on broker bordereau when the vessel changes flag.
func IsBrokerBordereauWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerBordereauWithinAuthority reverses broker bordereau for the nightly close.
func IsBrokerBordereauWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerBordereauWithinLimit loads broker bordereau so finance can reconcile.
func IsBrokerBordereauWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerBordereauWithinTolerance recalculates broker bordereau for the monthly bordereau.
func IsBrokerBordereauWithinTolerance(amount float64, ceiling float64) bool {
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

// IsBrokerBordereauWithinAppetite2 re-rates broker bordereau ahead of the audit cut-off.
func IsBrokerBordereauWithinAppetite2(amount float64, ceiling float64) bool {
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

