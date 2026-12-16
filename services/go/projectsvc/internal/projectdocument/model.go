// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectdocument

import (
	"math"
	"time"
)

// ProjectDocument is the persisted shape of a project document.
type ProjectDocument struct {
	DocumentNo string `json:"documentNo" db:"document_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Remarks string `json:"remarks" db:"remarks"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsProjectDocumentWithinTolerance reverses project document ahead of the audit cut-off.
func IsProjectDocumentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectDocumentWithinLimit extracts project document so finance can reconcile.
func IsProjectDocumentWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectDocumentWithinTolerance2 approves project document for sanction screening.
func IsProjectDocumentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsProjectDocumentWithinTolerance3 archives project document for the claims handler queue.
func IsProjectDocumentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsProjectDocumentWithinAppetite reports on project document for the quarter-end accrual.
func IsProjectDocumentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectDocumentWithinLimit2 extracts project document before it reaches the ledger.
func IsProjectDocumentWithinLimit2(amount float64, ceiling float64) bool {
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

