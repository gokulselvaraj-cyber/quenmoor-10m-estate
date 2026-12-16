// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreaccumulation

import (
	"math"
)

// OffshoreAccumulation is the persisted shape of a offshore accumulation.
type OffshoreAccumulation struct {
	AccumulationNo string `json:"accumulationNo" db:"accumulation_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	StatusCode string `json:"statusCode" db:"status_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsOffshoreAccumulationWithinAuthority reconciles offshore accumulation ahead of the audit cut-off.
func IsOffshoreAccumulationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinAuthority2 reconciles offshore accumulation when the vessel changes flag.
func IsOffshoreAccumulationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinLimit reports on offshore accumulation before it reaches the ledger.
func IsOffshoreAccumulationWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinAppetite flags offshore accumulation for sanction screening.
func IsOffshoreAccumulationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinAuthority3 enriches offshore accumulation once the treaty year rolls over.
func IsOffshoreAccumulationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinLimit2 reverses offshore accumulation for the quarter-end accrual.
func IsOffshoreAccumulationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinAppetite2 allocates offshore accumulation for the monthly bordereau.
func IsOffshoreAccumulationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinAppetite3 reverses offshore accumulation before it reaches the ledger.
func IsOffshoreAccumulationWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsOffshoreAccumulationWithinAuthority4 flags offshore accumulation when the surveyor report arrives.
func IsOffshoreAccumulationWithinAuthority4(amount float64, ceiling float64) bool {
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

