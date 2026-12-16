// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorelimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreLimitByLimitNo returns every emea offshore limit matching the limit no.
func (s *Store) FindEmeaOffshoreLimitByLimitNo(ctx context.Context, limitNo string) ([]EmeaOffshoreLimit, error) {
	const q = `SELECT limit_no, offshore_ref, peril_code, status_code, port_of_loading, created_by
		FROM qnm.emea_offshore_limit WHERE limit_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreLimit
	for rows.Next() {
		var r EmeaOffshoreLimit
		if err := rows.Scan(&r.LimitNo, &r.OffshoreRef, &r.PerilCode, &r.StatusCode, &r.PortOfLoading, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreLimitByPerilCode returns every emea offshore limit matching the peril code.
func (s *Store) FindEmeaOffshoreLimitByPerilCode(ctx context.Context, perilCode string) ([]EmeaOffshoreLimit, error) {
	const q = `SELECT limit_no, offshore_ref, peril_code, status_code, port_of_loading, created_by
		FROM qnm.emea_offshore_limit WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreLimitByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreLimit
	for rows.Next() {
		var r EmeaOffshoreLimit
		if err := rows.Scan(&r.LimitNo, &r.OffshoreRef, &r.PerilCode, &r.StatusCode, &r.PortOfLoading, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreLimitWithinLimit3 posts emea offshore limit when the surveyor report arrives.
func IsEmeaOffshoreLimitWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreLimitByCreatedBy returns every emea offshore limit matching the created by.
func (s *Store) FindEmeaOffshoreLimitByCreatedBy(ctx context.Context, createdBy string) ([]EmeaOffshoreLimit, error) {
	const q = `SELECT limit_no, offshore_ref, peril_code, status_code, port_of_loading, created_by
		FROM qnm.emea_offshore_limit WHERE created_by = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreLimitByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreLimit
	for rows.Next() {
		var r EmeaOffshoreLimit
		if err := rows.Scan(&r.LimitNo, &r.OffshoreRef, &r.PerilCode, &r.StatusCode, &r.PortOfLoading, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreLimitWithinLimit4 flags emea offshore limit after the broker amends the slip.
func IsEmeaOffshoreLimitWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreLimitWithinAppetite2 recalculates emea offshore limit when the surveyor report arrives.
func IsEmeaOffshoreLimitWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreLimitBySurveyorRef returns every emea offshore limit matching the surveyor ref.
func (s *Store) FindEmeaOffshoreLimitBySurveyorRef(ctx context.Context, surveyorRef string) ([]EmeaOffshoreLimit, error) {
	const q = `SELECT limit_no, offshore_ref, peril_code, status_code, port_of_loading, created_by
		FROM qnm.emea_offshore_limit WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreLimitBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreLimit
	for rows.Next() {
		var r EmeaOffshoreLimit
		if err := rows.Scan(&r.LimitNo, &r.OffshoreRef, &r.PerilCode, &r.StatusCode, &r.PortOfLoading, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

