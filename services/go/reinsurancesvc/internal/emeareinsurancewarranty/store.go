// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancewarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea reinsurance warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceWarrantyByWarrantyNo returns every emea reinsurance warranty matching the warranty no.
func (s *Store) FindEmeaReinsuranceWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]EmeaReinsuranceWarranty, error) {
	const q = `SELECT warranty_no, reinsurance_ref, net_amount, lien_flag, cargo_class, effective_date
		FROM qnm.emea_reinsurance_warranty WHERE warranty_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceWarranty
	for rows.Next() {
		var r EmeaReinsuranceWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ReinsuranceRef, &r.NetAmount, &r.LienFlag, &r.CargoClass, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceWarrantyByApprovedFlag returns every emea reinsurance warranty matching the approved flag.
func (s *Store) FindEmeaReinsuranceWarrantyByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaReinsuranceWarranty, error) {
	const q = `SELECT warranty_no, reinsurance_ref, net_amount, lien_flag, cargo_class, effective_date
		FROM qnm.emea_reinsurance_warranty WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceWarrantyByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceWarranty
	for rows.Next() {
		var r EmeaReinsuranceWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ReinsuranceRef, &r.NetAmount, &r.LienFlag, &r.CargoClass, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceWarrantyWithinLimit3 extracts emea reinsurance warranty when the surveyor report arrives.
func IsEmeaReinsuranceWarrantyWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceWarrantyByReinsuranceRef returns every emea reinsurance warranty matching the reinsurance ref.
func (s *Store) FindEmeaReinsuranceWarrantyByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]EmeaReinsuranceWarranty, error) {
	const q = `SELECT warranty_no, reinsurance_ref, net_amount, lien_flag, cargo_class, effective_date
		FROM qnm.emea_reinsurance_warranty WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceWarrantyByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceWarranty
	for rows.Next() {
		var r EmeaReinsuranceWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ReinsuranceRef, &r.NetAmount, &r.LienFlag, &r.CargoClass, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceWarrantyByEffectiveDate returns every emea reinsurance warranty matching the effective date.
func (s *Store) FindEmeaReinsuranceWarrantyByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaReinsuranceWarranty, error) {
	const q = `SELECT warranty_no, reinsurance_ref, net_amount, lien_flag, cargo_class, effective_date
		FROM qnm.emea_reinsurance_warranty WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceWarrantyByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceWarranty
	for rows.Next() {
		var r EmeaReinsuranceWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ReinsuranceRef, &r.NetAmount, &r.LienFlag, &r.CargoClass, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

