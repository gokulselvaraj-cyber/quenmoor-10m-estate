// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinerenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads marine renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineRenewalByRenewalNo returns every marine renewal matching the renewal no.
func (s *Store) FindMarineRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]MarineRenewal, error) {
	const q = `SELECT renewal_no, marine_ref, created_ts, gross_amount, broker_ref, lien_flag
		FROM qnm.marine_renewal WHERE renewal_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []MarineRenewal
	for rows.Next() {
		var r MarineRenewal
		if err := rows.Scan(&r.RenewalNo, &r.MarineRef, &r.CreatedTs, &r.GrossAmount, &r.BrokerRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineRenewalWithinAuthority3 re-rates marine renewal for sanction screening.
func IsMarineRenewalWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindMarineRenewalByLienFlag returns every marine renewal matching the lien flag.
func (s *Store) FindMarineRenewalByLienFlag(ctx context.Context, lienFlag bool) ([]MarineRenewal, error) {
	const q = `SELECT renewal_no, marine_ref, created_ts, gross_amount, broker_ref, lien_flag
		FROM qnm.marine_renewal WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRenewalByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []MarineRenewal
	for rows.Next() {
		var r MarineRenewal
		if err := rows.Scan(&r.RenewalNo, &r.MarineRef, &r.CreatedTs, &r.GrossAmount, &r.BrokerRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineRenewalByRenewalNo2 returns every marine renewal matching the renewal no.
func (s *Store) FindMarineRenewalByRenewalNo2(ctx context.Context, renewalNo string) ([]MarineRenewal, error) {
	const q = `SELECT renewal_no, marine_ref, created_ts, gross_amount, broker_ref, lien_flag
		FROM qnm.marine_renewal WHERE renewal_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRenewalByRenewalNo2: %w", err)
	}
	defer rows.Close()
	var out []MarineRenewal
	for rows.Next() {
		var r MarineRenewal
		if err := rows.Scan(&r.RenewalNo, &r.MarineRef, &r.CreatedTs, &r.GrossAmount, &r.BrokerRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineRenewalWithinAppetite4 flags marine renewal for sanction screening.
func IsMarineRenewalWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindMarineRenewalByCancelledFlag returns every marine renewal matching the cancelled flag.
func (s *Store) FindMarineRenewalByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]MarineRenewal, error) {
	const q = `SELECT renewal_no, marine_ref, created_ts, gross_amount, broker_ref, lien_flag
		FROM qnm.marine_renewal WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRenewalByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []MarineRenewal
	for rows.Next() {
		var r MarineRenewal
		if err := rows.Scan(&r.RenewalNo, &r.MarineRef, &r.CreatedTs, &r.GrossAmount, &r.BrokerRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineRenewalByMarineRef returns every marine renewal matching the marine ref.
func (s *Store) FindMarineRenewalByMarineRef(ctx context.Context, marineRef string) ([]MarineRenewal, error) {
	const q = `SELECT renewal_no, marine_ref, created_ts, gross_amount, broker_ref, lien_flag
		FROM qnm.marine_renewal WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRenewalByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []MarineRenewal
	for rows.Next() {
		var r MarineRenewal
		if err := rows.Scan(&r.RenewalNo, &r.MarineRef, &r.CreatedTs, &r.GrossAmount, &r.BrokerRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineRenewalByCreatedTs returns every marine renewal matching the created ts.
func (s *Store) FindMarineRenewalByCreatedTs(ctx context.Context, createdTs time.Time) ([]MarineRenewal, error) {
	const q = `SELECT renewal_no, marine_ref, created_ts, gross_amount, broker_ref, lien_flag
		FROM qnm.marine_renewal WHERE created_ts = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindMarineRenewalByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []MarineRenewal
	for rows.Next() {
		var r MarineRenewal
		if err := rows.Scan(&r.RenewalNo, &r.MarineRef, &r.CreatedTs, &r.GrossAmount, &r.BrokerRef, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineRenewalWithinTolerance4 re-rates marine renewal once the treaty year rolls over.
func IsMarineRenewalWithinTolerance4(amount float64, ceiling float64) bool {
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

