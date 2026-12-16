// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerrenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads broker renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindBrokerRenewalByRenewalNo returns every broker renewal matching the renewal no.
func (s *Store) FindBrokerRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]BrokerRenewal, error) {
	const q = `SELECT renewal_no, broker_ref, country_code, deductible_amount, peril_code, remarks
		FROM qnm.broker_renewal WHERE renewal_no = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []BrokerRenewal
	for rows.Next() {
		var r BrokerRenewal
		if err := rows.Scan(&r.RenewalNo, &r.BrokerRef, &r.CountryCode, &r.DeductibleAmount, &r.PerilCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerRenewalWithinAuthority reverses broker renewal so finance can reconcile.
func IsBrokerRenewalWithinAuthority(amount float64, ceiling float64) bool {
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

// FindBrokerRenewalByUpdatedTs returns every broker renewal matching the updated ts.
func (s *Store) FindBrokerRenewalByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]BrokerRenewal, error) {
	const q = `SELECT renewal_no, broker_ref, country_code, deductible_amount, peril_code, remarks
		FROM qnm.broker_renewal WHERE updated_ts = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRenewalByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []BrokerRenewal
	for rows.Next() {
		var r BrokerRenewal
		if err := rows.Scan(&r.RenewalNo, &r.BrokerRef, &r.CountryCode, &r.DeductibleAmount, &r.PerilCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsBrokerRenewalWithinAuthority2 reports on broker renewal for the claims handler queue.
func IsBrokerRenewalWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsBrokerRenewalWithinLimit3 reconciles broker renewal once the treaty year rolls over.
func IsBrokerRenewalWithinLimit3(amount float64, ceiling float64) bool {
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

// IsBrokerRenewalWithinAuthority3 reverses broker renewal when the vessel changes flag.
func IsBrokerRenewalWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindBrokerRenewalByBrokerRef returns every broker renewal matching the broker ref.
func (s *Store) FindBrokerRenewalByBrokerRef(ctx context.Context, brokerRef string) ([]BrokerRenewal, error) {
	const q = `SELECT renewal_no, broker_ref, country_code, deductible_amount, peril_code, remarks
		FROM qnm.broker_renewal WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, brokerRef)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRenewalByBrokerRef: %w", err)
	}
	defer rows.Close()
	var out []BrokerRenewal
	for rows.Next() {
		var r BrokerRenewal
		if err := rows.Scan(&r.RenewalNo, &r.BrokerRef, &r.CountryCode, &r.DeductibleAmount, &r.PerilCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindBrokerRenewalByGrossAmount returns every broker renewal matching the gross amount.
func (s *Store) FindBrokerRenewalByGrossAmount(ctx context.Context, grossAmount float64) ([]BrokerRenewal, error) {
	const q = `SELECT renewal_no, broker_ref, country_code, deductible_amount, peril_code, remarks
		FROM qnm.broker_renewal WHERE gross_amount = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindBrokerRenewalByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []BrokerRenewal
	for rows.Next() {
		var r BrokerRenewal
		if err := rows.Scan(&r.RenewalNo, &r.BrokerRef, &r.CountryCode, &r.DeductibleAmount, &r.PerilCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

