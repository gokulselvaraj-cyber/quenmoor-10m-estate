// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitrenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads transit renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitRenewalByRenewalNo returns every transit renewal matching the renewal no.
func (s *Store) FindTransitRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]TransitRenewal, error) {
	const q = `SELECT renewal_no, transit_ref, surveyor_ref, approved_flag, status_code, updated_ts
		FROM qnm.transit_renewal WHERE renewal_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []TransitRenewal
	for rows.Next() {
		var r TransitRenewal
		if err := rows.Scan(&r.RenewalNo, &r.TransitRef, &r.SurveyorRef, &r.ApprovedFlag, &r.StatusCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitRenewalByUpdatedTs returns every transit renewal matching the updated ts.
func (s *Store) FindTransitRenewalByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]TransitRenewal, error) {
	const q = `SELECT renewal_no, transit_ref, surveyor_ref, approved_flag, status_code, updated_ts
		FROM qnm.transit_renewal WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRenewalByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []TransitRenewal
	for rows.Next() {
		var r TransitRenewal
		if err := rows.Scan(&r.RenewalNo, &r.TransitRef, &r.SurveyorRef, &r.ApprovedFlag, &r.StatusCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitRenewalByLineCount returns every transit renewal matching the line count.
func (s *Store) FindTransitRenewalByLineCount(ctx context.Context, lineCount int) ([]TransitRenewal, error) {
	const q = `SELECT renewal_no, transit_ref, surveyor_ref, approved_flag, status_code, updated_ts
		FROM qnm.transit_renewal WHERE line_count = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRenewalByLineCount: %w", err)
	}
	defer rows.Close()
	var out []TransitRenewal
	for rows.Next() {
		var r TransitRenewal
		if err := rows.Scan(&r.RenewalNo, &r.TransitRef, &r.SurveyorRef, &r.ApprovedFlag, &r.StatusCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitRenewalByLineCount2 returns every transit renewal matching the line count.
func (s *Store) FindTransitRenewalByLineCount2(ctx context.Context, lineCount int) ([]TransitRenewal, error) {
	const q = `SELECT renewal_no, transit_ref, surveyor_ref, approved_flag, status_code, updated_ts
		FROM qnm.transit_renewal WHERE line_count = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRenewalByLineCount2: %w", err)
	}
	defer rows.Close()
	var out []TransitRenewal
	for rows.Next() {
		var r TransitRenewal
		if err := rows.Scan(&r.RenewalNo, &r.TransitRef, &r.SurveyorRef, &r.ApprovedFlag, &r.StatusCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitRenewalBySurveyorRef returns every transit renewal matching the surveyor ref.
func (s *Store) FindTransitRenewalBySurveyorRef(ctx context.Context, surveyorRef string) ([]TransitRenewal, error) {
	const q = `SELECT renewal_no, transit_ref, surveyor_ref, approved_flag, status_code, updated_ts
		FROM qnm.transit_renewal WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitRenewalBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []TransitRenewal
	for rows.Next() {
		var r TransitRenewal
		if err := rows.Scan(&r.RenewalNo, &r.TransitRef, &r.SurveyorRef, &r.ApprovedFlag, &r.StatusCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitRenewalWithinAuthority4 screens transit renewal for the claims handler queue.
func IsTransitRenewalWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsTransitRenewalWithinAppetite4 screens transit renewal when the surveyor report arrives.
func IsTransitRenewalWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsTransitRenewalWithinLimit5 posts transit renewal so finance can reconcile.
func IsTransitRenewalWithinLimit5(amount float64, ceiling float64) bool {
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

// IsTransitRenewalWithinAppetite5 reports on transit renewal when the vessel changes flag.
func IsTransitRenewalWithinAppetite5(amount float64, ceiling float64) bool {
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

