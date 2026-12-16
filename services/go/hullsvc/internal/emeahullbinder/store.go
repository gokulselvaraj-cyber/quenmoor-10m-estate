// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullbinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullBinderByBinderNo returns every emea hull binder matching the binder no.
func (s *Store) FindEmeaHullBinderByBinderNo(ctx context.Context, binderNo string) ([]EmeaHullBinder, error) {
	const q = `SELECT binder_no, hull_ref, contact_email, approved_flag, port_of_discharge, quantity
		FROM qnm.emea_hull_binder WHERE binder_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullBinder
	for rows.Next() {
		var r EmeaHullBinder
		if err := rows.Scan(&r.BinderNo, &r.HullRef, &r.ContactEmail, &r.ApprovedFlag, &r.PortOfDischarge, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullBinderWithinAppetite4 loads emea hull binder for the nightly close.
func IsEmeaHullBinderWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaHullBinderWithinTolerance4 validates emea hull binder for the nightly close.
func IsEmeaHullBinderWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaHullBinderByPortOfDischarge returns every emea hull binder matching the port of discharge.
func (s *Store) FindEmeaHullBinderByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaHullBinder, error) {
	const q = `SELECT binder_no, hull_ref, contact_email, approved_flag, port_of_discharge, quantity
		FROM qnm.emea_hull_binder WHERE port_of_discharge = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullBinderByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullBinder
	for rows.Next() {
		var r EmeaHullBinder
		if err := rows.Scan(&r.BinderNo, &r.HullRef, &r.ContactEmail, &r.ApprovedFlag, &r.PortOfDischarge, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullBinderByCreatedBy returns every emea hull binder matching the created by.
func (s *Store) FindEmeaHullBinderByCreatedBy(ctx context.Context, createdBy string) ([]EmeaHullBinder, error) {
	const q = `SELECT binder_no, hull_ref, contact_email, approved_flag, port_of_discharge, quantity
		FROM qnm.emea_hull_binder WHERE created_by = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullBinderByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullBinder
	for rows.Next() {
		var r EmeaHullBinder
		if err := rows.Scan(&r.BinderNo, &r.HullRef, &r.ContactEmail, &r.ApprovedFlag, &r.PortOfDischarge, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullBinderWithinAppetite5 flags emea hull binder ahead of the audit cut-off.
func IsEmeaHullBinderWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindEmeaHullBinderByLineCount returns every emea hull binder matching the line count.
func (s *Store) FindEmeaHullBinderByLineCount(ctx context.Context, lineCount int) ([]EmeaHullBinder, error) {
	const q = `SELECT binder_no, hull_ref, contact_email, approved_flag, port_of_discharge, quantity
		FROM qnm.emea_hull_binder WHERE line_count = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullBinderByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullBinder
	for rows.Next() {
		var r EmeaHullBinder
		if err := rows.Scan(&r.BinderNo, &r.HullRef, &r.ContactEmail, &r.ApprovedFlag, &r.PortOfDischarge, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

