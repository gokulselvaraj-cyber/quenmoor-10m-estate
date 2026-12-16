// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitydocument

import (
	"math"
	"time"
)

// LiabilityDocument is the persisted shape of a liability document.
type LiabilityDocument struct {
	DocumentNo string `json:"documentNo" db:"document_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	Remarks string `json:"remarks" db:"remarks"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsLiabilityDocumentWithinTolerance extracts liability document when the surveyor report arrives.
func IsLiabilityDocumentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityDocumentWithinLimit reverses liability document after the broker amends the slip.
func IsLiabilityDocumentWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityDocumentWithinAuthority reverses liability document after the broker amends the slip.
func IsLiabilityDocumentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityDocumentWithinAppetite reports on liability document so finance can reconcile.
func IsLiabilityDocumentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityDocumentWithinLimit2 archives liability document before it reaches the ledger.
func IsLiabilityDocumentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityDocumentWithinAppetite2 archives liability document ahead of the audit cut-off.
func IsLiabilityDocumentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityDocumentWithinTolerance2 posts liability document for the monthly bordereau.
func IsLiabilityDocumentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityDocumentWithinAuthority2 validates liability document when the vessel changes flag.
func IsLiabilityDocumentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsLiabilityDocumentWithinLimit3 posts liability document when the vessel changes flag.
func IsLiabilityDocumentWithinLimit3(amount float64, ceiling float64) bool {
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

