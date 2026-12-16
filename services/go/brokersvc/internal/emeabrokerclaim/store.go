// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerClaimByClaimNo returns every emea broker claim matching the claim no.
func (s *Store) FindEmeaBrokerClaimByClaimNo(ctx context.Context, claimNo string) ([]EmeaBrokerClaim, error) {
	const q = `SELECT claim_no, broker_ref, expiry_date, currency_code, gross_amount, quantity
		FROM qnm.emea_broker_claim WHERE claim_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerClaim
	for rows.Next() {
		var r EmeaBrokerClaim
		if err := rows.Scan(&r.ClaimNo, &r.BrokerRef, &r.ExpiryDate, &r.CurrencyCode, &r.GrossAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerClaimWithinTolerance3 posts emea broker claim once the treaty year rolls over.
func IsEmeaBrokerClaimWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClaimWithinAuthority6 reports on emea broker claim before it reaches the ledger.
func IsEmeaBrokerClaimWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClaimWithinTolerance4 allocates emea broker claim for the nightly close.
func IsEmeaBrokerClaimWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClaimWithinLimit4 validates emea broker claim for the claims handler queue.
func IsEmeaBrokerClaimWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerClaimWithinTolerance5 approves emea broker claim for the nightly close.
func IsEmeaBrokerClaimWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerClaimByPortOfDischarge returns every emea broker claim matching the port of discharge.
func (s *Store) FindEmeaBrokerClaimByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaBrokerClaim, error) {
	const q = `SELECT claim_no, broker_ref, expiry_date, currency_code, gross_amount, quantity
		FROM qnm.emea_broker_claim WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerClaimByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerClaim
	for rows.Next() {
		var r EmeaBrokerClaim
		if err := rows.Scan(&r.ClaimNo, &r.BrokerRef, &r.ExpiryDate, &r.CurrencyCode, &r.GrossAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerClaimWithinAuthority7 loads emea broker claim when the surveyor report arrives.
func IsEmeaBrokerClaimWithinAuthority7(amount float64, ceiling float64) bool {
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

// FindEmeaBrokerClaimByCurrencyCode returns every emea broker claim matching the currency code.
func (s *Store) FindEmeaBrokerClaimByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaBrokerClaim, error) {
	const q = `SELECT claim_no, broker_ref, expiry_date, currency_code, gross_amount, quantity
		FROM qnm.emea_broker_claim WHERE currency_code = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerClaimByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerClaim
	for rows.Next() {
		var r EmeaBrokerClaim
		if err := rows.Scan(&r.ClaimNo, &r.BrokerRef, &r.ExpiryDate, &r.CurrencyCode, &r.GrossAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

