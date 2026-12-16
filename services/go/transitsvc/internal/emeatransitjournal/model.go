// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitjournal

import (
	"math"
	"time"
)

// EmeaTransitJournal is the persisted shape of a emea transit journal.
type EmeaTransitJournal struct {
	JournalNo string `json:"journalNo" db:"journal_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Quantity int `json:"quantity" db:"quantity"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Priority int `json:"priority" db:"priority"`
}

// IsEmeaTransitJournalWithinAppetite re-rates emea transit journal after the broker amends the slip.
func IsEmeaTransitJournalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitJournalWithinTolerance loads emea transit journal for the monthly bordereau.
func IsEmeaTransitJournalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitJournalWithinLimit flags emea transit journal once the treaty year rolls over.
func IsEmeaTransitJournalWithinLimit(amount float64, ceiling float64) bool {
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

