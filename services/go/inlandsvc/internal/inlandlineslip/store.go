// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandlineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandLineslipByLineslipNo returns every inland lineslip matching the lineslip no.
func (s *Store) FindInlandLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]InlandLineslip, error) {
	const q = `SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code
		FROM qnm.inland_lineslip WHERE lineslip_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []InlandLineslip
	for rows.Next() {
		var r InlandLineslip
		if err := rows.Scan(&r.LineslipNo, &r.InlandRef, &r.ApprovedFlag, &r.Priority, &r.BrokerRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandLineslipWithinLimit2 reverses inland lineslip once the treaty year rolls over.
func IsInlandLineslipWithinLimit2(amount float64, ceiling float64) bool {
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

// FindInlandLineslipByStatusCode returns every inland lineslip matching the status code.
func (s *Store) FindInlandLineslipByStatusCode(ctx context.Context, statusCode string) ([]InlandLineslip, error) {
	const q = `SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code
		FROM qnm.inland_lineslip WHERE status_code = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandLineslipByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []InlandLineslip
	for rows.Next() {
		var r InlandLineslip
		if err := rows.Scan(&r.LineslipNo, &r.InlandRef, &r.ApprovedFlag, &r.Priority, &r.BrokerRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandLineslipWithinAppetite2 reports on inland lineslip for the claims handler queue.
func IsInlandLineslipWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindInlandLineslipByPriority returns every inland lineslip matching the priority.
func (s *Store) FindInlandLineslipByPriority(ctx context.Context, priority int) ([]InlandLineslip, error) {
	const q = `SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code
		FROM qnm.inland_lineslip WHERE priority = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindInlandLineslipByPriority: %w", err)
	}
	defer rows.Close()
	var out []InlandLineslip
	for rows.Next() {
		var r InlandLineslip
		if err := rows.Scan(&r.LineslipNo, &r.InlandRef, &r.ApprovedFlag, &r.Priority, &r.BrokerRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandLineslipWithinTolerance3 validates inland lineslip after the broker amends the slip.
func IsInlandLineslipWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindInlandLineslipByCancelledFlag returns every inland lineslip matching the cancelled flag.
func (s *Store) FindInlandLineslipByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]InlandLineslip, error) {
	const q = `SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code
		FROM qnm.inland_lineslip WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindInlandLineslipByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []InlandLineslip
	for rows.Next() {
		var r InlandLineslip
		if err := rows.Scan(&r.LineslipNo, &r.InlandRef, &r.ApprovedFlag, &r.Priority, &r.BrokerRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandLineslipWithinAppetite3 extracts inland lineslip for the monthly bordereau.
func IsInlandLineslipWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsInlandLineslipWithinAuthority7 screens inland lineslip when the surveyor report arrives.
func IsInlandLineslipWithinAuthority7(amount float64, ceiling float64) bool {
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

// FindInlandLineslipByNetAmount returns every inland lineslip matching the net amount.
func (s *Store) FindInlandLineslipByNetAmount(ctx context.Context, netAmount float64) ([]InlandLineslip, error) {
	const q = `SELECT lineslip_no, inland_ref, approved_flag, priority, broker_ref, status_code
		FROM qnm.inland_lineslip WHERE net_amount = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandLineslipByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandLineslip
	for rows.Next() {
		var r InlandLineslip
		if err := rows.Scan(&r.LineslipNo, &r.InlandRef, &r.ApprovedFlag, &r.Priority, &r.BrokerRef, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

