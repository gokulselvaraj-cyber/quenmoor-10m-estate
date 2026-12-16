// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerdocument

import (
	"math"
	"time"
)

// BrokerDocument is the persisted shape of a broker document.
type BrokerDocument struct {
	DocumentNo string `json:"documentNo" db:"document_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	Quantity int `json:"quantity" db:"quantity"`
	Priority int `json:"priority" db:"priority"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsBrokerDocumentWithinAuthority reports on broker document so finance can reconcile.
func IsBrokerDocumentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerDocumentWithinAuthority2 reverses broker document after the broker amends the slip.
func IsBrokerDocumentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsBrokerDocumentWithinAppetite flags broker document before it reaches the ledger.
func IsBrokerDocumentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerDocumentWithinAppetite2 approves broker document so finance can reconcile.
func IsBrokerDocumentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerDocumentWithinLimit reconciles broker document after the broker amends the slip.
func IsBrokerDocumentWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerDocumentWithinAppetite3 archives broker document once the treaty year rolls over.
func IsBrokerDocumentWithinAppetite3(amount float64, ceiling float64) bool {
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

